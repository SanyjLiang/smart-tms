/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
#include "DriverBankSelectionService.h"
#include "service/ServiceSupport.h"
#include "dao/driver/DriverDAO.h"
#include "dao/driver/bankcard/DriverBankDAO.h"

oatpp::List<DriverBankDTO::Wrapper> DriverBankSelectionService::queryByDriver(const DriverBankQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto result = oatpp::List<DriverBankDTO::Wrapper>::createShared();
    service_support::ActorContext actor;
    if (!query || !query->driverId || !service_support::resolveActor(payload, actor))
        return result;
    const auto driverId = query->driverId.getValue(0);
    if (service_support::isDriver(actor) && actor.actorId != driverId) return result;
    if (!DriverDAO().queryById(driverId, actor.enterpriseId))
        return result;
    for (auto& item : DriverBankDAO().queryByDriverId(driverId, actor.enterpriseId))
    {
        auto dto = DriverBankDTO::createShared();
        dto->bankId = item->getBankId();
        dto->bankName = item->getBankName();
        dto->accountName = item->getAccountName();
        dto->bankAccount = item->getBankAccount();
        dto->defaultFlag = item->getDefaultFlag() ? 1 : 0;
        result->push_back(dto);
    }
    return result;
}
