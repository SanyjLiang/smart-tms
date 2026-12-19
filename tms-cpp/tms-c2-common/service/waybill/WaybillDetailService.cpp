/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:47:00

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

#include "dao/waybill/WaybillDetailDAO.h"
#include <stdexcept>

WaybillDetailDTO::Wrapper WaybillDetailService::queryDetail(
	const WaybillDetailQuery::Wrapper& query, int64_t enterpriseId)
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

	WaybillDetailDAO dao;
	const PtrWaybillDetailDO record = dao.selectById(waybillId, enterpriseId);
	if (!record)
	{
		throw std::runtime_error("waybill not found");
	}

	auto data = WaybillDetailDTO::createShared();
	data->waybillId = static_cast<v_uint64>(record->getWaybillId());
	data->waybillNumber = record->getWaybillNumber();
	data->waybillStatus = static_cast<v_int32>(record->getWaybillStatus());
	data->routeName = record->getRouteName();
	data->leadSealNumber = record->getLeadSealNumber();
	data->driverName = record->getDriverName();
	data->vehicleNumber = record->getVehicleNumber();
	return data;
}
