/*
 Copyright Zero One Star. All rights reserved.

 @Author: Wudaotingfeng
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
#include "BankCardEditService.h"
#include "service/ServiceSupport.h"
#include "dao/driver/DriverDAO.h"
#include "dao/driver/bankcard/DriverBankDAO.h"
#include "id/SnowFlake.h"

int64_t BankCardEditService::addBankCard(const BankCardEditDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveDriver(payload, actor))
        return 0;
    if (!DriverDAO().queryById(actor.actorId, actor.enterpriseId)) return 0;
    DriverBankDAO dao;
    if (dao.existsByDriverAndAccount(actor.actorId, dto->bank_account.getValue({}), 0)) return 0;

    DriverBankDO data;
    data.setBankId(static_cast<int64_t>(SnowFlake::getInstance()->nextId()));
    data.setDriverId(actor.actorId);
    data.setBankType(dto->bank_type);
    data.setBankName(dto->bank_name ? dto->bank_name.getValue({}) : dto->bank_type.getValue({}));
    data.setBankBranchName(dto->bank_branch_name);
    data.setAccountName(dto->account_name);
    data.setBankAccount(dto->bank_account);
    if (dto->bank_card_front_attachment) data.setBankCardFrontAttachment(dto->bank_card_front_attachment);
    data.setDefaultFlag(dto->default_flag && dto->default_flag.getValue(0) == 1);
    data.setTaxpayerFlag(dto->taxpayer_flag && dto->taxpayer_flag.getValue(0) == 1);
    data.setDeletedFlag(false);
    data.setCreateUserId(actor.actorId);
    data.setCreateUserName(actor.actualName);
    data.setCreateUserType(actor.userType);
    data.setCreateUserTypeDesc(actor.userTypeDescription);
    data.setCreateTime(service_support::now());
    data.setUpdateTime(service_support::now());
    auto session = dao.getSqlSession();
    dao.setAutoRelease(false);
    session->beginTransaction();
    try
    {
        if (dao.insert(data) != 1)
            throw std::runtime_error("bank card insert failed");
        if (data.getDefaultFlag() && dao.clearDefaultFlag(actor.actorId, data.getBankId()) < 0)
            throw std::runtime_error("default bank card update failed");
        session->commitTransaction();
    }
    catch (...)
    {
        session->rollbackTransaction();
        delete session;
        return 0;
    }
    delete session;
    return data.getBankId();
}

bool BankCardEditService::modifyBankCard(const BankCardEditDTO::Wrapper& dto, const PayloadDTO& payload)
{
    service_support::ActorContext actor;
    if (!dto || !service_support::resolveDriver(payload, actor))
        return false;
    DriverBankDAO dao;
    auto current = dao.queryById(dto->bank_id.getValue(0), actor.actorId, actor.enterpriseId);
    if (!current) return false;
    if (dao.existsByDriverAndAccount(actor.actorId, dto->bank_account.getValue({}), current->getBankId())) return false;

    const bool defaultFlag = dto->default_flag && dto->default_flag.getValue(0) == 1;
    const bool taxpayerFlag = dto->taxpayer_flag && dto->taxpayer_flag.getValue(0) == 1;
    const bool changed =
        dto->bank_type.getValue({}) != current->getBankType() ||
        (dto->bank_name && dto->bank_name.getValue({}) != current->getBankName()) ||
        dto->bank_branch_name.getValue({}) != current->getBankBranchName() ||
        dto->account_name.getValue({}) != current->getAccountName() ||
        dto->bank_account.getValue({}) != current->getBankAccount() ||
        (dto->bank_card_front_attachment && dto->bank_card_front_attachment.getValue({}) != current->getBankCardFrontAttachment()) ||
        defaultFlag != current->getDefaultFlag() ||
        taxpayerFlag != current->getTaxpayerFlag();
    if (!changed) return true;

    DriverBankDO data;
    data.setBankId(current->getBankId());
    data.setBankType(dto->bank_type);
    if (dto->bank_name) data.setBankName(dto->bank_name);
    data.setBankBranchName(dto->bank_branch_name);
    data.setAccountName(dto->account_name);
    data.setBankAccount(dto->bank_account);
    if (dto->bank_card_front_attachment) data.setBankCardFrontAttachment(dto->bank_card_front_attachment);
    data.setDefaultFlag(defaultFlag);
    data.setTaxpayerFlag(taxpayerFlag);
    data.setUpdateTime(service_support::now());
    auto session = dao.getSqlSession();
    dao.setAutoRelease(false);
    session->beginTransaction();
    try
    {
        if (dao.update(data) < 1)
            throw std::runtime_error("bank card update failed");
        if (data.getDefaultFlag() && dao.clearDefaultFlag(actor.actorId, data.getBankId()) < 0)
            throw std::runtime_error("default bank card update failed");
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