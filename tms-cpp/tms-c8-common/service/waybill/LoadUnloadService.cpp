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
#include "dao/waybill/WaybillDetailDAO.h"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace
{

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
	const LoadUnloadRecordListQuery::Wrapper& query)
{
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
		dao.selectByWaybillId(waybillId, filterType, type);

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
	const LoadUnloadDetailQuery::Wrapper& query)
{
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
	const PtrWaybillVoucherDO record = dao.selectById(voucherId);
	if (!record)
	{
		throw std::runtime_error("load/unload record not found");
	}

	auto data = LoadUnloadDetailDTO::createShared();
	ZO_STAR_DOMAIN_DO_TO_DTO_1(data, record,
		voucherId, WaybillVoucherId, waybillId, WaybillId, type, Type,
		location, Location, longitude, Longitude, latitude, Latitude,
		attachment, Attachment, sceneAttachment, SceneAttachment,
		poundListAttachment, PoundListAttachment, operateTime, CreateTime);
	// The pound weight is not stored in t_waybill_voucher, keep it null
	return data;
}

namespace
{
	// Generate a unique voucher ID, the high part is the timestamp in
	// milliseconds and the low part is a process level sequence number
	uint64_t nextVoucherId()
	{
		static std::atomic<uint64_t> sequence{0};
		const uint64_t timestamp = static_cast<uint64_t>(
			std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::system_clock::now().time_since_epoch()).count());
		const uint64_t suffix = sequence.fetch_add(1) & 0xFFFFF;
		return (timestamp << 20) | suffix;
	}

	// Copy the stored voucher into the response DTO
	LoadUnloadDetailDTO::Wrapper toDetailDTO(const WaybillVoucherDO& record)
	{
		auto data = LoadUnloadDetailDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(data, record,
			voucherId, WaybillVoucherId, waybillId, WaybillId, type, Type,
			location, Location, longitude, Longitude, latitude, Latitude,
			attachment, Attachment, sceneAttachment, SceneAttachment,
			poundListAttachment, PoundListAttachment, operateTime, CreateTime);
		return data;
	}

	// The waybill must accept load / unload records, 30 completed and
	// 50 cancelled mean the waybill is closed for the driver
	void validateWaybillOpen(const PtrWaybillDetailDO& waybill)
	{
		if (!waybill)
		{
			throw std::invalid_argument("waybill not found");
		}
		if (waybill->getWaybillStatus() >= 30)
		{
			throw std::invalid_argument(
				"waybill is cut off, load / unload is not allowed");
		}
	}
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

	// The uploader is stored, so the token payload must carry a user
	if (payload.getId().empty())
	{
		throw std::invalid_argument("user is required");
	}
	const uint64_t operatorId = std::stoull(payload.getId());

	// The waybill must exist and must still accept load / unload records
	WaybillDetailDAO waybillDao;
	validateWaybillOpen(waybillDao.selectById(waybillId));

	// The table keeps at most one voucher of each type for one waybill
	WaybillVoucherDAO voucherDao;
	if (!voucherDao.selectByWaybillId(waybillId, true, type).empty())
	{
		throw std::invalid_argument(
			"load / unload record of this type already exists");
	}

	WaybillVoucherDO data;
	data.setWaybillVoucherId(nextVoucherId());
	data.setWaybillId(waybillId);
	data.setType(type);
	data.setAttachment(dto->attachment.getValue(""));
	data.setSceneAttachment(dto->sceneAttachment.getValue(""));
	data.setPoundListAttachment(dto->poundListAttachment.getValue(""));
	data.setLocation(dto->location.getValue(""));
	data.setLongitude(dto->longitude.getValue(""));
	data.setLatitude(dto->latitude.getValue(""));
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

	auto result = toDetailDTO(data);
	result->poundWeight = dto->poundWeight;
	return result;
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::modifyRecord(
	const ModifyLoadUnloadDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	// The operator is not written on modification, the creator is kept
	(void)payload;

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
	const PtrWaybillVoucherDO record = voucherDao.selectById(voucherId);
	if (!record)
	{
		throw std::runtime_error("load / unload record not found");
	}

	const uint64_t waybillId = record->getWaybillId();
	if (waybillId != static_cast<uint64_t>(dto->waybillId.getValue(0)))
	{
		throw std::invalid_argument(
			"load / unload record does not belong to the waybill");
	}

	WaybillDetailDAO waybillDao;
	validateWaybillOpen(waybillDao.selectById(waybillId));

	// The type of an existing voucher is read only, it keeps the stored value
	record->setAttachment(dto->attachment.getValue(""));
	record->setSceneAttachment(dto->sceneAttachment.getValue(""));
	record->setPoundListAttachment(dto->poundListAttachment.getValue(""));
	record->setLocation(dto->location.getValue(""));
	record->setLongitude(dto->longitude.getValue(""));
	record->setLatitude(dto->latitude.getValue(""));
	record->setCreateTime(dto->operateTime.getValue(""));

	// A zero affected count only means that the stored values already equal the
	// requested ones, MySQL does not report an unchanged row
	voucherDao.update(*record);

	auto result = toDetailDTO(*record);
	result->poundWeight = dto->poundWeight;
	return result;
}
