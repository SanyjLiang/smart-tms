#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/26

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
#ifndef TMS_C6_DRIVER_BANK_DO_H
#define TMS_C6_DRIVER_BANK_DO_H

#include <cstdint>
#include "../DoInclude.h"

class DriverBankDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, bankId, BankId);
    MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::string, bankType, BankType);
    MYSQL_SYNTHESIZE(std::string, bankName, BankName);
    MYSQL_SYNTHESIZE(std::string, bankBranchName, BankBranchName);
    MYSQL_SYNTHESIZE(std::string, accountName, AccountName);
    MYSQL_SYNTHESIZE(std::string, bankAccount, BankAccount);
    MYSQL_SYNTHESIZE(std::string, bankCardFrontAttachment, BankCardFrontAttachment);
    MYSQL_SYNTHESIZE(bool, defaultFlag, DefaultFlag);
    MYSQL_SYNTHESIZE(bool, taxpayerFlag, TaxpayerFlag);
    MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DriverBankDO() : BaseDO("t_driver_bank")
    {
        MYSQL_ADD_FIELD_PK("bank_id", "ll", bankId);
        MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
        MYSQL_ADD_FIELD_NULLABLE("bank_type", "s", bankType, false);
        MYSQL_ADD_FIELD_NULLABLE("bank_name", "s", bankName, false);
        MYSQL_ADD_FIELD_NULLABLE("bank_branch_name", "s", bankBranchName, false);
        MYSQL_ADD_FIELD_NULLABLE("account_name", "s", accountName, false);
        MYSQL_ADD_FIELD_NULLABLE("bank_account", "s", bankAccount, false);
        MYSQL_ADD_FIELD_NULLABLE("bank_card_front_attachment", "s", bankCardFrontAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("default_flag", "b", defaultFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("taxpayer_flag", "b", taxpayerFlag, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "b", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, false);
    }
};

using PtrDriverBankDO = std::shared_ptr<DriverBankDO>;

#endif // TMS_C6_DRIVER_BANK_DO_H
