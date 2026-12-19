#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
 @Date: 2026/11/25 16:38:39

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
#ifndef _DRIVER_BANK_DO_H_
#define _DRIVER_BANK_DO_H_
#include <cstdint>
#include "../DoInclude.h"

/**
 * DriverBank data object, mapped to table t_driver_bank.
 */
class DriverBankDO : public BaseDO
{
	// Primary key, Bank id
	MYSQL_SYNTHESIZE(int64_t, bankId, BankId);
	// Driver id
	MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
	// Bank type
	MYSQL_SYNTHESIZE(string, bankType, BankType);
	// Bank name
	MYSQL_SYNTHESIZE(string, bankName, BankName);
	// Bank branch name
	MYSQL_SYNTHESIZE(string, bankBranchName, BankBranchName);
	// Account name
	MYSQL_SYNTHESIZE(string, accountName, AccountName);
	// Bank account
	MYSQL_SYNTHESIZE(string, bankAccount, BankAccount);
	// Bank card front attachment
	MYSQL_SYNTHESIZE(string, bankCardFrontAttachment, BankCardFrontAttachment);
	// Default flag
	MYSQL_SYNTHESIZE(bool, defaultFlag, DefaultFlag);
	// Taxpayer flag
	MYSQL_SYNTHESIZE(bool, taxpayerFlag, TaxpayerFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create user type
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// Create user type desc
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DriverBankDO() : BaseDO("t_driver_bank")
	{
		MYSQL_ADD_FIELD_PK("bank_id", "ll", bankId);
		MYSQL_ADD_FIELD("driver_id", "ll", driverId);
		MYSQL_ADD_FIELD("bank_type", "s", bankType);
		MYSQL_ADD_FIELD("bank_name", "s", bankName);
		MYSQL_ADD_FIELD("bank_branch_name", "s", bankBranchName);
		MYSQL_ADD_FIELD("account_name", "s", accountName);
		MYSQL_ADD_FIELD("bank_account", "s", bankAccount);
		MYSQL_ADD_FIELD_NULLABLE("bank_card_front_attachment", "s", bankCardFrontAttachment, true);
		MYSQL_ADD_FIELD("default_flag", "b", defaultFlag);
		MYSQL_ADD_FIELD_NULLABLE("taxpayer_flag", "b", taxpayerFlag, true);
		MYSQL_ADD_FIELD("deleted_flag", "b", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;

#endif // !_DRIVER_BANK_DO_H_
