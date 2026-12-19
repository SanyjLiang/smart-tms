/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:50:00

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
#include "LoadUnloadService.h"

#include "dao/waybill/WaybillVoucherDAO.h"
#include "ScopedSqlTransaction.h"
#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace
{

	// Copy the stored voucher into the response DTO
	LoadUnloadDetailDTO::Wrapper toDetailDTO(const WaybillVoucherDO& record)
	{
		auto data = LoadUnloadDetailDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(data, record,
			voucherId, WaybillVoucherId, waybillId, WaybillId, type, Type,
			location, Location, longitude, Longitude, latitude, Latitude,
			attachment, Attachment, sceneAttachment, SceneAttachment,
			poundListAttachment, PoundListAttachment, operateTime, CreateTime);
		if (record.poundWeight) data->poundWeight = *record.poundWeight;
		return data;
	}

	LoadUnloadDetailDTO::Wrapper finishWrite(WaybillVoucherDAO& dao, const WaybillVoucherDO& record,
		int64_t enterpriseId, ScopedSqlTransaction& transaction)
	{
		dao.updateWaybill(record, enterpriseId);
		auto saved = dao.selectById(record.getWaybillVoucherId(), enterpriseId);
		if (!saved) throw std::runtime_error("load / unload record not found");
		auto result = toDetailDTO(*saved);
		transaction.commit();
		return result;
	}

	// The load / unload type is 1 load, 2 unload
	void validateType(int32_t type)
	{
		if (type != 1 && type != 2)
		{
			throw std::invalid_argument("type must be 1 (load) or 2 (unload)");
		}
	}
}

LoadUnloadRecordListDTO::Wrapper LoadUnloadService::queryRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query, int64_t enterpriseId)
{
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}
	if (!query)
	{
		throw std::invalid_argument("query is required");
	}
	if (!query->waybillId || query->waybillId.getValue(0) == 0)
	{
		throw std::invalid_argument("waybillId is required and must be a positive integer");
	}

	const uint64_t waybillId =
		static_cast<uint64_t>(query->waybillId.getValue(0));
	const bool filterType = query->type != nullptr;
	const int32_t type = filterType ? query->type.getValue(0) : 0;
	if (filterType)
	{
		validateType(type);
	}

	WaybillVoucherDAO dao;
	const std::list<PtrWaybillVoucherDO> records =
		dao.selectByWaybillId(waybillId, enterpriseId, filterType, type);

	auto data = LoadUnloadRecordListDTO::createShared();
	for (const auto& record : records)
	{
		auto item = LoadUnloadRecordListItemDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO_1(item, record,
			voucherId, WaybillVoucherId, type, Type,
			location, Location, operateTime, CreateTime);
		data->rows->push_back(item);
	}
	return data;
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::queryDetail(
	const LoadUnloadDetailQuery::Wrapper& query, int64_t enterpriseId)
{
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}
	if (!query)
	{
		throw std::invalid_argument("query is required");
	}
	if (!query->voucherId || query->voucherId.getValue(0) == 0)
	{
		throw std::invalid_argument("voucherId is required and must be a positive integer");
	}

	const uint64_t voucherId =
		static_cast<uint64_t>(query->voucherId.getValue(0));

	WaybillVoucherDAO dao;
	const PtrWaybillVoucherDO record = dao.selectById(voucherId, enterpriseId);
	if (!record)
	{
		throw std::runtime_error("load/unload record not found");
	}

	return toDetailDTO(*record);
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::addRecord(
	const AddLoadUnloadDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	if (!dto)
	{
		throw std::invalid_argument("request body is required");
	}
	const std::string error = dto->validate();
	if (!error.empty())
	{
		throw std::invalid_argument(error);
	}

	const uint64_t waybillId = static_cast<uint64_t>(dto->waybillId.getValue(0));
	const int32_t type = static_cast<int32_t>(dto->type.getValue(0));

	const auto enterpriseId = payload.getEnterpriseId();
	if (enterpriseId <= 0) throw std::invalid_argument("enterprise is required");
	const auto userId = payload.getId();
	uint64_t operatorId = 0;
	const auto end = userId.data() + userId.size();
	const auto parsed = std::from_chars(userId.data(), end, operatorId);
	if (parsed.ec != std::errc{} || parsed.ptr != end || !operatorId)
		throw std::invalid_argument("user is required");

	WaybillVoucherDAO voucherDao;
	ScopedSqlTransaction transaction(voucherDao.getSqlSession());
	voucherDao.lockOpenWaybill(waybillId, enterpriseId);
	if (!voucherDao.selectByWaybillId(waybillId, enterpriseId, true, type).empty())
	{
		throw std::invalid_argument(
			"load / unload record of this type already exists");
	}

	WaybillVoucherDO data;
	// The modify endpoint accepts a signed 64-bit voucher ID.
	const auto id = voucherDao.getSqlSession()->executeQueryNumerical("SELECT UUID_SHORT() & 9223372036854775807");
	if (!id) throw std::runtime_error("Unable to generate voucher ID");
	data.setWaybillVoucherId(id);
	data.setWaybillId(waybillId);
	data.setType(type);
	data.setAttachment(dto->attachment.getValue(""));
	data.setSceneAttachment(dto->sceneAttachment.getValue(""));
	data.setPoundListAttachment(dto->poundListAttachment.getValue(""));
	data.setLocation(dto->location.getValue(""));
	if (dto->longitude && !dto->longitude->empty()) data.setLongitude(*dto->longitude);
	if (dto->latitude && !dto->latitude->empty()) data.setLatitude(*dto->latitude);
	// The area code is not supplied by the client yet
	data.setAdcode(std::string());
	data.setCreateUserId(operatorId);
	data.setCreateUserName(payload.getUsername());
	data.setCreateUserType(payload.getUserType());
	data.setCreateUserTypeDesc(payload.getUserTypeDesc());
	// The upload time chosen on the client is stored as the create time
	data.setCreateTime(dto->operateTime.getValue(""));

	if (voucherDao.insert(data) != 1)
	{
		throw std::runtime_error("load / unload record insert failed");
	}

	if (dto->poundWeight) data.poundWeight = *dto->poundWeight;
	return finishWrite(voucherDao, data, enterpriseId, transaction);
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::modifyRecord(
	const ModifyLoadUnloadDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	const auto enterpriseId = payload.getEnterpriseId();
	if (enterpriseId <= 0) throw std::invalid_argument("enterprise is required");

	if (!dto)
	{
		throw std::invalid_argument("request body is required");
	}
	const std::string error = dto->validate();
	if (!error.empty())
	{
		throw std::invalid_argument(error);
	}

	const uint64_t voucherId = static_cast<uint64_t>(dto->voucherId.getValue(0));

	WaybillVoucherDAO voucherDao;
	ScopedSqlTransaction transaction(voucherDao.getSqlSession());
	const uint64_t waybillId = dto->waybillId.getValue(0);
	voucherDao.lockOpenWaybill(waybillId, enterpriseId);
	const PtrWaybillVoucherDO record = voucherDao.selectById(voucherId, enterpriseId);
	if (!record)
	{
		throw std::runtime_error("load / unload record not found");
	}

	if (record->getWaybillId() != waybillId || record->getType() != dto->type.getValue(0))
	{
		throw std::invalid_argument("voucher does not match the waybill and type");
	}

	record->setAttachment(dto->attachment.getValue(""));
	record->setSceneAttachment(dto->sceneAttachment.getValue(""));
	record->setPoundListAttachment(dto->poundListAttachment.getValue(""));
	record->setLocation(dto->location.getValue(""));
	record->setLongitude(dto->longitude.getValue(""));
	record->setLatitude(dto->latitude.getValue(""));
	record->setCreateTime(dto->operateTime.getValue(""));

	record->poundWeight.reset();
	if (dto->poundWeight) record->poundWeight = *dto->poundWeight;
	voucherDao.updateVoucher(*record);
	return finishWrite(voucherDao, *record, enterpriseId, transaction);
}
