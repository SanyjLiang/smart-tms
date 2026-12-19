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
#include "WaybillCompleteService.h"
#include "service/ServiceSupport.h"
#include "dao/common/waybill/WaybillDAO.h"
#include "dao/common/waybill/WaybillVoucherDAO.h"

bool WaybillCompleteService::completeWaybill(const WaybillCompleteDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    int64_t waybillId = 0;
    if (!dto || !service_support::resolveDriver(payload, actor) ||
        !service_support::parsePositiveId(dto->waybillId.getValue({}), waybillId)) return false;
    auto waybill = WaybillDAO().queryById(waybillId, actor.enterpriseId);
    if (!waybill || waybill->getDriverId() != actor.actorId || waybill->getWaybillStatus() != 20) return false;
    auto vouchers = WaybillVoucherDAO().queryByWaybillId(waybillId);
    if (vouchers.empty()) return false;
    const int finalType = vouchers.back()->getType();
    if (finalType != 2 && finalType != 102) return false;

    WaybillDAO dao;
    auto session = dao.getSqlSession();
    dao.setAutoRelease(false);
    session->beginTransaction();
    try
    {
        if (dao.completeWaybill(waybillId, actor.actorId, actor.enterpriseId,
            dto->receiveGoodsTime.getValue({})) != 1)
            throw std::runtime_error("waybill completion failed");
        session->commitTransaction();
    }
    catch (...)
    {
        session->rollbackTransaction();
        delete session;
        return false;
    }
    delete session;
    return true;
}