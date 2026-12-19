/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#include "WaybillDetailService.h"
#include "WaybillConverter.h"
#include "dao/hermir/ReadQuery.h"
#include <stdexcept>

WaybillDetailDTO::Wrapper WaybillDetailService::queryDetail(const WaybillDetailQuery::Wrapper& query)
{
	hermir::requireDatabase();
	if (!query)
		throw std::invalid_argument("query is required");
	if (!query->waybillId || query->waybillId.getValue(0) == 0)
		throw std::invalid_argument("waybillId is required and must be a positive integer");

	WaybillDetailRow row;
	WaybillLoadUnloadDAO().selectWaybillDetail(query->waybillId.getValue(0), row);
	if (!row.found)
		throw std::runtime_error("waybill not found");

	auto detail = WaybillDetailDTO::createShared();
	detail->waybillId = row.waybillId;
	detail->waybillNumber = row.waybillNumber;
	detail->waybillStatus = row.waybillStatus;
	detail->routeName = row.routeName;
	detail->leadSealNumber = row.leadSealNumber;
	detail->driverName = row.driverName;
	detail->vehicleNumber = row.vehicleNumber;
	return detail;
}

LoadUnloadRecordListDTO::Wrapper WaybillDetailService::queryRecordList(const LoadUnloadRecordListQuery::Wrapper& query)
{
	hermir::requireDatabase();
	if (!query)
		throw std::invalid_argument("query is required");
	if (!query->waybillId || query->waybillId.getValue(0) == 0)
		throw std::invalid_argument("waybillId is required and must be a positive integer");
	const bool filterType = query->type != nullptr;
	if (filterType && query->type.getValue(0) != 1 && query->type.getValue(0) != 2)
		throw std::invalid_argument("type must be 1 (load) or 2 (unload)");

	const auto records = WaybillLoadUnloadDAO().selectVoucherList(
		query->waybillId.getValue(0), filterType, query->type.getValue(0));

	auto listDTO = LoadUnloadRecordListDTO::createShared();
	listDTO->rows = oatpp::List<oatpp::Object<LoadUnloadRecordItemDTO>>::createShared();

	for (const auto& record : records)
	{
		auto item = LoadUnloadRecordItemDTO::createShared();
		item->voucherId = record.voucherId;
		item->type = record.type;
		item->location = record.location;
		item->operateTime = record.createTime;
		listDTO->rows->push_back(item);
	}
	return listDTO;
}

LoadUnloadDetailDTO::Wrapper WaybillDetailService::queryLoadUnloadDetail(const LoadUnloadDetailQuery::Wrapper& query)
{
	hermir::requireDatabase();
	if (!query)
		throw std::invalid_argument("query is required");
	if (!query->voucherId || query->voucherId.getValue(0) == 0)
		throw std::invalid_argument("voucherId is required and must be a positive integer");

	WaybillVoucherRow row;
	WaybillLoadUnloadDAO().selectVoucher(query->voucherId.getValue(0), row);
	if (row.voucherId == 0)
		throw std::runtime_error("load/unload record not found");
	return toLoadUnloadDetailDTO(row);
}
