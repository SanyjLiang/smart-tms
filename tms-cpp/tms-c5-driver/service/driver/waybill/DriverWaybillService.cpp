/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
 @Date: 2026/11/28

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
#include "DriverWaybillService.h"
#include "service/ServiceSupport.h"
#include "dao/common/waybill/WaybillDAO.h"

namespace
{
    std::string statusName(int status)
    {
        if (status == 10) return ZH_WORDS_GETTER("driver-waybill.status.10");
        if (status == 20) return ZH_WORDS_GETTER("driver-waybill.status.20");
        if (status == 30) return ZH_WORDS_GETTER("driver-waybill.status.30");
        if (status == 50) return ZH_WORDS_GETTER("driver-waybill.status.50");
        return "Unknown";
    }
}

DriverWaybillPageDTO::Wrapper DriverWaybillService::queryPage(const DriverWaybillQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto page = DriverWaybillPageDTO::createShared();
    service_support::ActorContext actor;
    if (!query || !service_support::resolveDriver(payload, actor))
        return page;
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    WaybillDAO dao;
    page->total = dao.countByDriver(query, actor.actorId, actor.enterpriseId);
    if (page->total.getValue(0) > 0)
    {
        for (auto& item : dao.selectByDriver(query, actor.actorId, actor.enterpriseId))
        {
            auto dto = DriverWaybillDTO::createShared();
            dto->waybillId = std::to_string(item.waybillId);
            dto->waybillNumber = item.waybillNumber;
            dto->waybillStatus = item.waybillStatus;
            dto->statusName = statusName(item.waybillStatus);
            dto->shipperName = item.shipperName;
            dto->driverName = item.driverName;
            dto->driverPhone = item.driverPhone;
            dto->vehicleNumber = item.vehicleNumber;
            dto->loadAddress = item.loadAddress;
            dto->unloadAddress = item.unloadAddress;
            dto->expenseStatus = item.expenseStatus;
            dto->expenseStatusName = item.expenseStatus == 2 ? ZH_WORDS_GETTER("driver-waybill.expense-status.2") : (item.expenseStatus == 1 ? ZH_WORDS_GETTER("driver-waybill.expense-status.1") : "");
            dto->createTime = item.createTime;
            page->addData(dto);
        }
    }
    page->calcPages();
    return page;
}