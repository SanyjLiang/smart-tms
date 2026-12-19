/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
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
#include "BankCardQueryService.h"
#include "service/ServiceSupport.h"
#include "dao/driver/DriverDAO.h"
#include "dao/driver/bankcard/DriverBankDAO.h"

namespace
{
    BankCardDTO::Wrapper toDto(const PtrDriverBankDO& card, bool mask)
    {
        auto dto = BankCardDTO::createShared();
        dto->bankCardId = std::to_string(card->getBankId());
        dto->driverId = std::to_string(card->getDriverId());
        dto->accountName = card->getAccountName();
        dto->bankAccount = mask ? service_support::maskBankAccount(card->getBankAccount()) : card->getBankAccount();
        dto->bankName = card->getBankName();
        dto->branchName = card->getBankBranchName();
        dto->isDefault = card->getDefaultFlag() ? 1 : 0;
        dto->isTaxpayerInfo = card->getTaxpayerFlag() ? 1 : 0;
        dto->cardFrontImg = card->getBankCardFrontAttachment();
        return dto;
    }
}

BankCardListDTO::Wrapper BankCardQueryService::queryList(const PayloadDTO& payload)
{
    auto result = BankCardListDTO::createShared();
    service_support::ActorContext actor;
    if (!service_support::resolveDriver(payload, actor))
        return result;
    if (!DriverDAO().queryById(actor.actorId, actor.enterpriseId)) return result;
    for (auto& card : DriverBankDAO().queryByDriverId(actor.actorId, actor.enterpriseId))
        result->list->push_back(toDto(card, true));
    return result;
}

BankCardDTO::Wrapper BankCardQueryService::queryOne(int64_t bankCardId, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (bankCardId <= 0 || !service_support::resolveDriver(payload, actor)) return nullptr;
    auto card = DriverBankDAO().queryById(bankCardId, actor.actorId, actor.enterpriseId);
    return card ? toDto(card, true) : nullptr;
}