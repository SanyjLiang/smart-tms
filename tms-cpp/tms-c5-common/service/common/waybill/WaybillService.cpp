/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#include "WaybillService.h"
#include "service/ServiceSupport.h"
#include "dao/common/waybill/OrderDAO.h"

WaybillDetailDTO::Wrapper WaybillService::getById(uint64_t waybillId, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!service_support::resolveActor(payload, actor))
        throw std::runtime_error("waybill not found");

    auto row = OrderDAO().queryWaybillDetail(waybillId, actor.enterpriseId);
    if (!row || (service_support::isDriver(actor) && row->driverId != static_cast<uint64_t>(actor.actorId)))
        throw std::runtime_error("waybill not found");

    auto dto = WaybillDetailDTO::createShared();
    dto->waybillId = row->waybillId;
    dto->waybillNumber = row->waybillNumber;
    dto->waybillStatus = row->waybillStatus;
    dto->routeName = row->routeName;
    dto->leadSealNumber = row->leadSealNumber;
    dto->driverName = row->driverName;
    dto->vehicleNumber = row->vehicleNumber;
    return dto;
}
