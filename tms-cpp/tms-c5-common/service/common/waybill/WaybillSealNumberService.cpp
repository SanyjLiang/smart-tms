/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
#include "WaybillSealNumberService.h"
#include "service/ServiceSupport.h"
#include "dao/common/waybill/WaybillDAO.h"
#include "dao/common/waybill/OrderDAO.h"

bool WaybillSealNumberService::modifySealNumber(const WaybillSealNumberDTO::Wrapper& dto, const PayloadDTO& payload, std::string& updateTime)
{
    updateTime.clear();
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveActor(payload, actor)) return false;
    auto waybill = WaybillDAO().queryById(dto->waybillId.getValue(0), actor.enterpriseId);
    if (!waybill || waybill->getWaybillStatus() == 50 || waybill->getSubmitReceiveFlag() != 0) return false;
    auto order = OrderDAO().queryById(waybill->getOrderId(), actor.enterpriseId);
    if (!order || (order->getContainerBusinessTypeId() <= 0 && order->getCabinetId() <= 0)) return false;
    if (service_support::isDriver(actor) && waybill->getDriverId() != actor.actorId) return false;
    if (dto->previousLeadSealNumber && !dto->previousLeadSealNumber->empty() &&
        waybill->getLeadSealNumber() != dto->previousLeadSealNumber.getValue({})) return false;
    if (waybill->getLeadSealNumber() == dto->leadSealNumber.getValue({}))
    {
        updateTime = service_support::now();
        return true;
    }
    if (WaybillDAO().updateLeadSealNumber(dto->waybillId.getValue(0), actor.enterpriseId, dto->leadSealNumber.getValue({})) != 1)
        return false;
    updateTime = service_support::now();
    return true;
}