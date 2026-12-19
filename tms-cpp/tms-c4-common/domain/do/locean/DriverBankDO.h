#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: locean
 @Date: 2026/11/25 00:00:00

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
#ifndef C4_COMMON_LOCEAN_DRIVER_BANK_DO_H
#define C4_COMMON_LOCEAN_DRIVER_BANK_DO_H

#include <cstdint>
#include "../DoInclude.h"

class DriverBankDO : public BaseDO
{
    // 银行卡记录的主键，不是银行卡账号。
    MYSQL_SYNTHESIZE(std::int64_t, bankId, BankId);
    // 银行卡所属司机 ID，对应列表筛选条件 driver_id。
    MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::string, bankType, BankType);
    MYSQL_SYNTHESIZE(std::string, bankName, BankName);
    MYSQL_SYNTHESIZE(std::string, bankBranchName, BankBranchName);
    // 开户人名，与银行名称 bank_name 不同。
    MYSQL_SYNTHESIZE(std::string, accountName, AccountName);
    // 银行卡账号用字符串保存，避免丢失前导零。
    MYSQL_SYNTHESIZE(std::string, bankAccount, BankAccount);
    // 银行卡正面附件引用，数据库允许为 NULL。
    MYSQL_SYNTHESIZE(std::string, bankCardFrontAttachment, BankCardFrontAttachment);
    MYSQL_SYNTHESIZE(std::int32_t, defaultFlag, DefaultFlag);
    // 纳税人标记允许为 NULL；未赋值时不要当作显式设置为 0。
    MYSQL_SYNTHESIZE(std::int32_t, taxpayerFlag, TaxpayerFlag);
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::int32_t, createUserType, CreateUserType);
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
        MYSQL_ADD_FIELD_NULLABLE("default_flag", "i", defaultFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("taxpayer_flag", "i", taxpayerFlag, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;

#endif // C4_COMMON_LOCEAN_DRIVER_BANK_DO_H
