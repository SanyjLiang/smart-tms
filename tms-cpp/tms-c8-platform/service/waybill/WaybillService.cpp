/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#include "WaybillService.h"

#include "dao/waybill/WaybillDAO.h"

#include <list>
#include <stdexcept>

WaybillPageDTO::Wrapper WaybillService::queryWaybills(
	const WaybillQuery::Wrapper& query, int64_t enterpriseId)
{
	if (!query)
	{
		throw std::invalid_argument("query is required");
	}
	if (enterpriseId <= 0)
	{
		throw std::invalid_argument("enterprise is required");
	}

	const int64_t pageIndex = query->pageIndex.getValue(1);
	const int64_t pageSize = query->pageSize.getValue(10);
	if (pageIndex < 1 || pageIndex > 1000000000)
	{
		throw std::invalid_argument("pageIndex is out of range");
	}
	if (pageSize < 1 || pageSize > 100)
	{
		throw std::invalid_argument("pageSize is out of range");
	}

	WaybillDAO dao;
	auto page = WaybillPageDTO::createShared();
	page->pageIndex = pageIndex;
	page->pageSize = pageSize;
	page->rows = oatpp::List<WaybillDTO::Wrapper>::createShared();

	page->total = static_cast<int64_t>(dao.count(query, enterpriseId));
	page->calcPages();
	if (page->total == 0)
	{
		return page;
	}

	const std::list<PtrWaybillListDO> rows = dao.selectWithPage(query, enterpriseId);
	for (const auto& row : rows)
	{
		auto dto = WaybillDTO::createShared();
		dto->waybillId = static_cast<v_uint64>(row->getWaybillId());
		dto->waybillNumber = row->getWaybillNumber();
		dto->waybillStatus = static_cast<v_int32>(row->getWaybillStatus());
		dto->auditStatus = static_cast<v_int32>(row->getAuditStatus());
		dto->orderId = static_cast<v_uint64>(row->getOrderId());
		dto->shipperId = static_cast<v_uint64>(row->getShipperId());
		dto->shipperName = row->getShipperName();
		dto->enterpriseId = static_cast<v_uint64>(row->getEnterpriseId());
		dto->orderType = static_cast<v_int32>(row->getOrderType());
		dto->driverId = static_cast<v_uint64>(row->getDriverId());
		dto->driverName = row->getDriverName();
		dto->driverTelephone = row->getDriverTelephone();
		dto->vehicleId = static_cast<v_uint64>(row->getVehicleId());
		dto->vehicleNumber = row->getVehicleNumber();
		dto->fleetId = static_cast<v_uint64>(row->getFleetId());
		dto->fleetName = row->getFleetName();
		dto->receiveAmount = row->getReceiveAmount();
		dto->payableAmount = row->getPayableAmount();
		dto->salaryAmount = row->getSalaryAmount();
		dto->carCostAmount = row->getCarCostAmount();
		dto->paidAmount = row->getPaidAmount();
		dto->profitAmount = row->getProfitAmount();
		dto->payStatus = static_cast<v_int32>(row->getPayStatus());
		dto->settleType = static_cast<v_int32>(row->getSettleType());
		dto->settleMode = static_cast<v_int32>(row->getSettleMode());
		dto->routeName = row->getRouteName();
		dto->distance = static_cast<v_int64>(row->getDistance());
		dto->loadTime = row->getLoadTime();
		dto->unloadTime = row->getUnloadTime();
		dto->completeTime = row->getCompleteTime();
		dto->createUserName = row->getCreateUserName();
		dto->createTime = row->getCreateTime();
		dto->updateTime = row->getUpdateTime();
		page->addData(dto);
	}

	return page;
}
