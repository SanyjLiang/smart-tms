#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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

#include "../DoInclude.h"

/**
 * Driver bank card data object, maps to table t_driver_bank.
 */
class DriverBankDO : public BaseDO
{
	// Bank card ID
	MYSQL_SYNTHESIZE(uint64_t, bankId, BankId);
	// Driver ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// Bank type
	MYSQL_SYNTHESIZE(string, bankType, BankType);
	// Bank name
	MYSQL_SYNTHESIZE(string, bankName, BankName);
	// Bank branch name
	MYSQL_SYNTHESIZE(string, bankBranchName, BankBranchName);
	// Account name
	MYSQL_SYNTHESIZE(string, accountName, AccountName);
	// Bank account number
	MYSQL_SYNTHESIZE(string, bankAccount, BankAccount);
	// Front attachment of bank card
	MYSQL_SYNTHESIZE(string, bankCardFrontAttachment, BankCardFrontAttachment);
	// Default flag
	MYSQL_SYNTHESIZE(int, defaultFlag, DefaultFlag);
	// Taxpayer flag
	MYSQL_SYNTHESIZE(int, taxpayerFlag, TaxpayerFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Creator user type
	MYSQL_SYNTHESIZE(string, createUserType, CreateUserType);
	// Creator user type description
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DriverBankDO() : BaseDO("t_driver_bank")
	{
		MYSQL_ADD_FIELD_PK("bank_id", "ull", bankId);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD_NULLABLE("bank_type", "s", bankType, true);
		MYSQL_ADD_FIELD("bank_name", "s", bankName);
		MYSQL_ADD_FIELD_NULLABLE("bank_branch_name", "s", bankBranchName, true);
		MYSQL_ADD_FIELD_NULLABLE("account_name", "s", accountName, true);
		MYSQL_ADD_FIELD_NULLABLE("bank_account", "s", bankAccount, true);
		MYSQL_ADD_FIELD_NULLABLE("bank_card_front_attachment", "s", bankCardFrontAttachment, true);
		MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
		MYSQL_ADD_FIELD("taxpayer_flag", "i", taxpayerFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type", "s", createUserType, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, true);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<DriverBankDO> PtrDriverBankDO;

#endif // !_DRIVER_BANK_DO_H_
