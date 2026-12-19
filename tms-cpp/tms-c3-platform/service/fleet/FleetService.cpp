/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/11/26 13:58:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

	  https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "FleetService.h"
#include "../../dao/fleet/FleetDAO.h"
#include <domain/do/FleetDO.h>
#include <SimpleDateTimeFormat.h>
#include "../../dao/fleet/FleetItemDAO.h"
#include <domain/do/FleetItemDO.h>
#include <domain/do/DriverListDO.h>
#include "id/SnowFlake.h"
#include <domain/do/VehicleDO.h>
#include "Macros.h"
#include "ServerInfo.h"
#include "RedisClient.h"
#include "NacosClient.h"
#include "../../domain/bo/FleetVehicleInfoCache.h"
#include "../../domain/bo/FleetDriverInfoCache.h"

// Remove the cached vehicle list of one fleet after its vehicle association changes.
namespace
{
	void removeFleetVehicleCache(uint64_t fleetId, uint64_t enterpriseId)
	{
		if (fleetId == 0 || enterpriseId == 0)
		{
			return;
		}

		try
		{
			FleetVehicleInfoCache cache(std::to_string(fleetId), std::to_string(enterpriseId));
			if (!cache.remCurrentFleetVehicleInfoCache())
			{
				std::cerr << "remove fleet vehicle cache failed, fleetId="
					<< fleetId << ", enterpriseId=" << enterpriseId << std::endl;
			}
		}
		catch (const std::exception& e)
		{
			std::cerr << "remove fleet vehicle cache exception: " << e.what() << std::endl;
		}
		catch (...)
		{
			std::cerr << "remove fleet vehicle cache unknown exception" << std::endl;
		}
	}
}

bool FleetService::deleteFleet(const FleetDeleteDTO::Wrapper& dto)
{
	// Build the DO object
	FleetDO data;
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, FleetId, fleetId);
	// Current enterprise
	data.setEnterpriseId(dto->getPayload()->getEnterpriseId());
	// Operator id
	data.setUpdateUserId(static_cast<int64_t>(std::stoll(dto->getPayload()->getId())));
	// Operator name
	data.setUpdateUserName(dto->getPayload()->getUsername());
	// Update time
	data.setUpdateTime(SimpleDateTimeFormat::format());
	// Soft delete flag
	data.setDeletedFlag(static_cast<int32_t>(1));
	// Execute the soft delete
	FleetDAO dao;
	const int affected = dao.deleteFleet(data);
	if (affected != 1)
	{
		return false;
	}

	// 数据库删除已完成，尝试删除其对应的缓存
	// 目前只有车队车辆缓存，其他缓存等其他接口创建
	try
	{
		FleetVehicleInfoCache cache(std::to_string(data.getFleetId()),std::to_string(data.getEnterpriseId()));

		if (!cache.remCurrentFleetVehicleInfoCache())
		{
			std::cerr << "remove fleet vehicle cache failed, fleetId="
				<< data.getFleetId()
				<< ", enterpriseId=" << data.getEnterpriseId()
				<< std::endl;
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "remove fleet vehicle cache exception: " << e.what() << std::endl;
	}
	catch (...)
	{
		std::cerr << "remove fleet vehicle cache unknown exception" << std::endl;
	}

	return true;
}

bool FleetService::auditFleet(const FleetAuditDTO::Wrapper& dto)
{
	// Build the DO object
	FleetDO data;
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, FleetId, fleetId,AuditStatus,auditStatus,AuditRemark,auditRemark);
	// Current enterprise
	data.setEnterpriseId(dto->getPayload()->getEnterpriseId());
	// Operator id
	data.setUpdateUserId(static_cast<int64_t>(std::stoll(dto->getPayload()->getId())));
	// Operator name
	data.setUpdateUserName(dto->getPayload()->getUsername());
	// Update time
	data.setUpdateTime(SimpleDateTimeFormat::format());
	// Execute the audit
	FleetDAO dao;
	return dao.auditFleet(data) == 1;
}

FleetVehicleDTO::Wrapper FleetService::listAllFleetVehicle(const uint64_t& fleetId, const uint64_t& enterpriseId)
{
	// 初始化用于序列化和反序列化的mapper
	static const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();

	// 先访问redis
	FleetVehicleInfoCache cache(std::to_string(fleetId), std::to_string(enterpriseId));
	auto cachedJson = cache.getCurrentFleetVehicleInfoFromCache();

	if (!cachedJson.empty())
	{
		try
		{
			auto cached = mapper->readFromString<FleetVehicleDTO::Wrapper>(cachedJson);
			if (cached && cached->fleetVehicles)
			{
				return cached;
			}

			// Cached value is structurally invalid: remove it instead of
			// falling back to the database on every request.
			cache.remCurrentFleetVehicleInfoCache();
		}
		catch (const std::exception& e)
		{
			std::cerr << "invalid fleet vehicle cache, key="
				<< "fleet:vehicle:" << fleetId << ":" << enterpriseId
				<< ", error=" << e.what() << std::endl;
			cache.remCurrentFleetVehicleInfoCache();
		}
	}

	// redis无缓存，直接读数据库，并加入缓存
	// 构建返回对象
	auto resDTO = FleetVehicleDTO::createShared();
	// 查询车队车辆列表
	FleetDAO dao;
	auto result = dao.listAllFleetVehicle(fleetId,enterpriseId);
	// 将DO转换成DTO
	for (auto& sub : result)
	{
		auto dto = FleetVehicleListDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub, vehicleNumber, VehicleNumber, vehicleType, VehicleType);
		resDTO->addData(dto);
	}

	// 加入缓存并设置ttl，空结果也进行缓存，防止缓存穿透(具体是防止被反复无缓存的请求打穿)
	try
	{
		auto js = mapper->writeToString(resDTO);
		const long ttl = result.empty() ? 30 : 300;

		if (!cache.setCurrentFleetVehicleInfoCache(js, ttl))
		{
			// 设置缓存失败时，也不让当前请求失效，直接将数据库的数据传给用户
			// 也不删除可能有效的缓存值(防止有效的缓存被删除后，造成缓存穿透)
			std::cerr << "set fleet vehicle cache failed, fleetId=" << fleetId
				<< ", enterpriseId=" << enterpriseId << std::endl;
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "set fleet vehicle cache failed: " << e.what()<<", fleetId = " << fleetId
			<< ", enterpriseId=" << enterpriseId << std::endl;
	}

	return resDTO;
}

FleetDetailDTO::Wrapper FleetService::getById(int64_t fleetId)
{
	FleetDAO dao;
	auto res = dao.selectById(fleetId);
	if (!res)
		return nullptr;

	auto dto = FleetDetailDTO::createShared();

	ZO_STAR_DOMAIN_DO_TO_DTO_1(
		dto,
		res,
		shorthandCode, ShorthandCode,
		fleetName, FleetName,
		captainName, CaptainName,
		captainTelephone, CaptainPhone,
		remark, Remark,
		captainIdCard, CaptainIdCard,
		captainIdCardFrontPic, CaptainIdCardFrontPic,
		captainIdCardBackPic, CaptainIdCardBackPic,
		createUserName, CreateUserName,
		createTime, CreateTime
	);
	dto->banks = List<FleetBankDTO::Wrapper>::createShared();

	auto bankRows = dao.selectBanksByFleetId(fleetId);
	for (const auto& row : bankRows)
	{
		auto bank = FleetBankDTO::createShared();

		ZO_STAR_DOMAIN_DO_TO_DTO_1(
			bank,
			row,
			accountName, AccountName,
			bankAccount, BankAccount,
			bankName, BankName,
			bankBranchName, BankBranchName,
			attachment, Attachment,
			defaultFlag, DefaultFlag
		);

		dto->banks->push_back(bank);
	}
	return dto;
}

std::string FleetService::saveVehicleAddDate(const VehicleAddDTO::Wrapper& dto)
{
	if (!dto || !dto->fleetId || !dto->vehicleId || !dto->getPayload())
		return "";

	FleetItemDO data;
	data.setFleetItemId(SnowFlake::getInstance()->nextId());
	data.setFleetId(dto->fleetId.getValue(0));
	data.setItemId(dto->vehicleId.getValue(0));
	data.setItemType(static_cast<int32_t>(2));
	data.setCreateUserName(dto->getPayload()->getUsername());
	const std::string userId = dto->getPayload()->getId();
	try
	{
		data.setCreateUserId(userId.empty() ? 0 : std::stoull(userId));
	}
	catch (...)
	{
		return "";
	}
	data.setUpdateTime(SimpleDateTimeFormat::format());
	data.setCreateTime(SimpleDateTimeFormat::format());

	FleetItemDAO dao;
	if (dao.insert(data) != 1)
	{
		return "";
	}

	// The vehicle list cache of this fleet is stale after a new vehicle is added.
	const uint64_t enterpriseId = static_cast<uint64_t>(dto->getPayload()->getEnterpriseId());
	removeFleetVehicleCache(data.getFleetId(), enterpriseId);

	return std::to_string(data.getFleetItemId());
}

std::string FleetService::saveData(const FleetAddDTO::Wrapper& dto)
{
	// Build the fleet base info and captain info
	FleetDO fleet;
	ZO_STAR_DOMAIN_DTO_TO_DO(fleet, dto,
		FleetName, fleetName,
		ManagerId, managerId,
		ShorthandCode, shorthandCode,
		Remark, remark,
		CaptainName, captainName,
		CaptainPhone, captainPhone,
		CaptainIdCardBackPic, captainIdCardBackPic,
		CaptainIdCardFrontPic, captainIdCardFrontPic,
		CaptainIdCard, captainIdCard
	);

	// Creator and enterprise come from the JWT payload
	fleet.setCreateUserName(dto->getPayload()->getUsername());
	fleet.setCreateUserId(std::stoll(dto->getPayload()->getId()));
	fleet.setEnterpriseId(dto->getPayload()->getEnterpriseId());

	// Generate the fleet id with the snowflake algorithm
	const uint64_t fleetId = SnowFlake::getInstance()->nextId();
	fleet.setFleetId(fleetId);
	// Default audit status: 1 pending
	fleet.setAuditStatus(1);
	// Default delete flag: 0 not deleted
	fleet.setDeletedFlag(0);
	fleet.setCreateTime(SimpleDateTimeFormat::format());
	fleet.setUpdateTime(SimpleDateTimeFormat::format());
	fleet.setUpdateUserId(fleet.getCreateUserId());
	fleet.setUpdateUserName(fleet.getCreateUserName());

	FleetDAO dao;
	if (dao.insert(fleet) != 1)
		return "";

	// Build the bank card info, it is optional
	FleetBankDO bank;
	ZO_STAR_DOMAIN_DTO_TO_DO(bank, dto,
		AccountName, accountName,
		BankAccount, bankAccount,
		BankType, bankType,
		BankName, bankName,
		BankBranchName, bankBranchName,
		DefaultFlag, defaultFlag,
		Attachment, attachment
	);

	// defaultFlag does not count when deciding whether bank info was submitted
	const bool hasBankInfo =
		(dto->bankType && !dto->bankType->empty()) ||
		(dto->bankName && !dto->bankName->empty()) ||
		(dto->accountName && !dto->accountName->empty()) ||
		(dto->bankAccount && !dto->bankAccount->empty()) ||
		(dto->bankBranchName && !dto->bankBranchName->empty()) ||
		(dto->attachment && !dto->attachment->empty());

	if (hasBankInfo)
	{
		const uint64_t bankId = SnowFlake::getInstance()->nextId();
		bank.setBankId(bankId);
		bank.setFleetId(fleetId);
		bank.setDeletedFlag(0);
		bank.setCreateTime(SimpleDateTimeFormat::format());
		bank.setUpdateTime(SimpleDateTimeFormat::format());

		if (dao.insert(bank) != 1)
			return "";
	}

	return std::to_string(fleetId);
}

bool FleetService::removeVehicle(uint64_t fleetItemId, uint64_t enterpriseId)
{
	if (fleetItemId == 0 || enterpriseId == 0)
		return false;

	FleetItemDAO dao;
	// The fleet id is required to locate the vehicle list cache entry.
	const uint64_t fleetId = dao.selectFleetIdByFleetItemId(fleetItemId, enterpriseId);
	if (dao.deleteVehicleByFleetItemId(fleetItemId, enterpriseId) != 1)
	{
		return false;
	}

	// The vehicle list cache of this fleet is stale after a vehicle is removed.
	removeFleetVehicleCache(fleetId, enterpriseId);
	return true;
}

bool FleetService::updateData(const FleetDTO::Wrapper& dto)
{
	// Load the fleet that is going to be updated
	FleetDAO dao;
	// DTO 已校验 ID，转换为数据库查询使用的 uint64_t
	const uint64_t fleetId = std::stoull(dto->fleetId.getValue(""));
	auto oldFleet = dao.selectById(fleetId);
	if (!oldFleet)
		return false;

	// Compare only the fields supplied by the request, omitted fields keep their old values
	const auto changed = [](const auto& value, const auto& oldValue)
	{
		return value && value.getValue({}) != oldValue;
	};

	const bool fleetChanged =
		changed(dto->managerId, oldFleet->getManagerId()) ||
		changed(dto->fleetName, oldFleet->getFleetName()) ||
		changed(dto->shorthandCode, oldFleet->getShorthandCode()) ||
		changed(dto->remark, oldFleet->getRemark()) ||
		changed(dto->captainName, oldFleet->getCaptainName()) ||
		changed(dto->captainPhone, oldFleet->getCaptainPhone()) ||
		changed(dto->captainIdCardBackPic, oldFleet->getCaptainIdCardBackPic()) ||
		changed(dto->captainIdCardFrontPic, oldFleet->getCaptainIdCardFrontPic()) ||
		changed(dto->captainIdCard, oldFleet->getCaptainIdCard());

	if (fleetChanged)
	{
		FleetDO fleet;
		ZO_STAR_DOMAIN_DTO_TO_DO(fleet, dto,
			FleetName, fleetName,
			ManagerId, managerId,
			ShorthandCode, shorthandCode,
			Remark, remark,
			CaptainName, captainName,
			CaptainPhone, captainPhone,
			CaptainIdCardBackPic, captainIdCardBackPic,
			CaptainIdCardFrontPic, captainIdCardFrontPic,
			CaptainIdCard, captainIdCard
		);

		// 使用转换后的数值设置车队主键
		fleet.setFleetId(fleetId);

		fleet.setUpdateUserName(dto->getPayload()->getUsername());
		fleet.setUpdateUserId(std::stoll(dto->getPayload()->getId()));
		fleet.setUpdateTime(SimpleDateTimeFormat::format());

		if (dao.update(fleet) != 1)
			return false;
	}

	// Update the optional bank card of the fleet
	auto bankRows = dao.selectBanksByFleetId(fleetId);

	FleetBankDO bank;
	ZO_STAR_DOMAIN_DTO_TO_DO(bank, dto,
		AccountName, accountName,
		BankAccount, bankAccount,
		BankType, bankType,
		BankName, bankName,
		BankBranchName, bankBranchName,
		DefaultFlag, defaultFlag,
		Attachment, attachment
	);

	if (bankRows.empty())
	{
		// defaultFlag is always supplied, so it does not decide whether bank info was submitted
		const bool hasBankInfo =
			(dto->bankType && !dto->bankType->empty()) ||
			(dto->bankName && !dto->bankName->empty()) ||
			(dto->accountName && !dto->accountName->empty()) ||
			(dto->bankAccount && !dto->bankAccount->empty()) ||
			(dto->bankBranchName && !dto->bankBranchName->empty()) ||
			(dto->attachment && !dto->attachment->empty());

		if (!hasBankInfo)
			return true;

		const uint64_t bankId = SnowFlake::getInstance()->nextId();
		bank.setBankId(bankId);
		bank.setFleetId(fleetId);
		bank.setDeletedFlag(0);
		bank.setCreateTime(SimpleDateTimeFormat::format());
		bank.setUpdateTime(SimpleDateTimeFormat::format());
		bank.setAccountName(dto->accountName.getValue({}));
		bank.setBankAccount(dto->bankAccount.getValue({}));
		bank.setBankName(dto->bankName.getValue({}));
		bank.setBankBranchName(dto->bankBranchName.getValue({}));

		return dao.insert(bank) == 1;
	}

	// Update the first existing bank card only when one of its fields changed
	const auto& oldBank = bankRows.front();
	const bool bankChanged =
		changed(dto->bankType, oldBank->getBankType()) ||
		changed(dto->bankName, oldBank->getBankName()) ||
		changed(dto->accountName, oldBank->getAccountName()) ||
		changed(dto->bankAccount, oldBank->getBankAccount()) ||
		changed(dto->bankBranchName, oldBank->getBankBranchName()) ||
		changed(dto->attachment, oldBank->getAttachment()) ||
		changed(dto->defaultFlag, oldBank->getDefaultFlag());

	if (!bankChanged)
		return true;

	bank.setBankId(oldBank->getBankId());
	bank.setUpdateTime(SimpleDateTimeFormat::format());
	return dao.update(bank) == 1;
}

DriverPageDTO::Wrapper FleetService::listdrivers(const DriverQuery::Wrapper& query, uint64_t enterpriseId)
{
	// Mapper used to serialize and deserialize the cached page
	static const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();

	// Read the cache key parts before querying the database
	const uint64_t fleetId = (query && query->fleetId) ? query->fleetId.getValue(0) : 0;
	const uint64_t pageIndex = query ? query->pageIndex.getValue(1) : 1;
	const uint64_t pageSize = query ? query->pageSize.getValue(10) : 10;

	// Access redis first
	FleetDriverInfoCache cache(std::to_string(fleetId), std::to_string(enterpriseId),
		pageIndex, pageSize);
	auto cachedJson = cache.getCurrentFleetDriverInfoFromCache();

	if (!cachedJson.empty())
	{
		try
		{
			auto cached = mapper->readFromString<DriverPageDTO::Wrapper>(cachedJson);
			if (cached && cached->rows)
			{
				return cached;
			}

			// Cached value is structurally invalid: remove it instead of
			// falling back to the database on every request.
			cache.remCurrentFleetDriverInfoCache();
		}
		catch (const std::exception& e)
		{
			std::cerr << "invalid fleet driver cache, key="
				<< "fleet:driver:" << fleetId << ":" << enterpriseId << ":"
				<< pageIndex << ":" << pageSize
				<< ", error=" << e.what() << std::endl;
			cache.remCurrentFleetDriverInfoCache();
		}
	}

	// No cache, query the database and fill the cache
	auto pages = DriverPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	FleetItemDAO dao;
	uint64_t count = dao.countDrivers(query);
	if (count > 0)
	{
		pages->total = static_cast<int64_t>(count);
		pages->calcPages();
		std::list<PtrDriverListDO> result = dao.selectDriverJoinWithPage(query);

		for (PtrDriverListDO& sub : result)
		{
			auto dto = DriverListDTO::createShared();
			ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub,
				driverId, DriverId,
				driverName, DriverName,
				telephone, Telephone,
				vehicleClass, VehicleClass
			);
			pages->addData(dto);
		}
	}

	// Cache the page. An empty page is cached with a short ttl to avoid
	// repeated database queries for invalid fleet ids.
	try
	{
		if (!pages->rows)
		{
			pages->rows = oatpp::List<DriverListDTO::Wrapper>::createShared();
		}

		auto js = mapper->writeToString(pages);
		const long ttl = count == 0 ? 30 : 60;

		if (!cache.setCurrentFleetDriverInfoCache(js, ttl))
		{
			std::cerr << "set fleet driver cache failed, fleetId=" << fleetId
				<< ", enterpriseId=" << enterpriseId
				<< ", pageIndex=" << pageIndex
				<< ", pageSize=" << pageSize << std::endl;
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "set fleet driver cache failed: " << e.what()
			<< ", fleetId=" << fleetId << ", enterpriseId=" << enterpriseId << std::endl;
	}
	catch (...)
	{
		std::cerr << "set fleet driver cache failed, fleetId=" << fleetId
			<< ", enterpriseId=" << enterpriseId << std::endl;
	}

	return pages;
}

FleetPageDTO::Wrapper FleetService::listAll(const FleetQuery::Wrapper& query)
{
	// Prepare the paged result object
	auto pages = FleetPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// Count the fleets that match the condition
	FleetDAO dao;
	uint64_t count = dao.count(query);
	if (count == 0)
	{
		return pages;
	}

	// Query the current page
	pages->total = static_cast<int64_t>(count);
	pages->calcPages();
	std::list<PtrFleetDO> result = dao.selectWithPage(query);

	// Convert DO to DTO
	for (PtrFleetDO& sub : result)
	{
		auto dto = FleetListDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, sub,
			fleetId, FleetId,
			fleetName, FleetName,
			captainName, CaptainName,
			captainTelephone, CaptainPhone,
			auditStatus, AuditStatus);
		pages->addData(dto);
	}

	return pages;
}
