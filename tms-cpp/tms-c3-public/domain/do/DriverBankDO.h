#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:51:41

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
#ifndef _DRIVERBANK_DO_
#define _DRIVERBANK_DO_
#include "DoInclude.h"

#include <cstdint>
/**
 * t_driver_bank数据库实体类
 */
class DriverBankDO : public BaseDO {
	// ---------- 基础信息 ----------
	MYSQL_SYNTHESIZE(uint64_t, bankId, BankId);
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(string, bankType, BankType);
	MYSQL_SYNTHESIZE(string, bankName, BankName);
	MYSQL_SYNTHESIZE(string, bankBranchName, BankBranchName);
	MYSQL_SYNTHESIZE(string, accountName, AccountName);
	MYSQL_SYNTHESIZE(string, bankAccount, BankAccount);
	MYSQL_SYNTHESIZE(string, bankCardFrontAttachment, BankCardFrontAttachment);

	// ---------- 标志位 ----------
	MYSQL_SYNTHESIZE(int, defaultFlag, DefaultFlag);
	MYSQL_SYNTHESIZE(int, taxpayerFlag, TaxpayerFlag);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);

	// ---------- 创建人 ----------
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);

	// ---------- 时间 ----------
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DriverBankDO() : BaseDO("t_driver_bank") {
		MYSQL_ADD_FIELD_PK("bank_id", "ull", bankId);

		// ---------- 基础信息 ----------
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("bank_type", "s", bankType);
		MYSQL_ADD_FIELD("bank_name", "s", bankName);
		MYSQL_ADD_FIELD("bank_branch_name", "s", bankBranchName);
		MYSQL_ADD_FIELD("account_name", "s", accountName);
		MYSQL_ADD_FIELD("bank_account", "s", bankAccount);
		MYSQL_ADD_FIELD("bank_card_front_attachment", "s", bankCardFrontAttachment);

		// ---------- 标志位 ----------
		MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
		MYSQL_ADD_FIELD("taxpayer_flag", "i", taxpayerFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);

		// ---------- 创建人 ----------
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);

		// ---------- 时间 ----------
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;
#endif // !_DRIVERBANK_DO_