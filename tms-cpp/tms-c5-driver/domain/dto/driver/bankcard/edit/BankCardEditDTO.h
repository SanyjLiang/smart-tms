#pragma once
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
#ifndef _BANK_CARD_EDIT_DTO_
#define _BANK_CARD_EDIT_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Bank card data of the driver side, it is the body of the add and the
 * modify interface. Every field name is the column name of t_driver_bank.
 */
class BankCardEditDTO : public oatpp::DTO
{
	DTO_INIT(BankCardEditDTO, DTO);

	// Bank card primary key, mapped from t_driver_bank.bank_id
	API_DTO_FIELD_DEFAULT(Int64, bank_id, ZH_WORDS_GETTER("driver_bank.bank_id"));
	// Driver primary key, mapped from t_driver_bank.driver_id
	API_DTO_FIELD_DEFAULT(Int64, driver_id, ZH_WORDS_GETTER("driver_bank.driver_id"));
	// Bank type, mapped from t_driver_bank.bank_type
	API_DTO_FIELD_DEFAULT(String, bank_type, ZH_WORDS_GETTER("driver_bank.bank_type"));
	// Bank name, mapped from t_driver_bank.bank_name
	API_DTO_FIELD_DEFAULT(String, bank_name, ZH_WORDS_GETTER("driver_bank.bank_name"));
	// Branch name, mapped from t_driver_bank.bank_branch_name
	API_DTO_FIELD_DEFAULT(String, bank_branch_name, ZH_WORDS_GETTER("driver_bank.bank_branch_name"));
	// Account name, mapped from t_driver_bank.account_name
	API_DTO_FIELD_DEFAULT(String, account_name, ZH_WORDS_GETTER("driver_bank.account_name"));
	// Bank account number, mapped from t_driver_bank.bank_account
	API_DTO_FIELD_DEFAULT(String, bank_account, ZH_WORDS_GETTER("driver_bank.bank_account"));
	// Front photo of the bank card, a file key of t_file
	API_DTO_FIELD_DEFAULT(String, bank_card_front_attachment, ZH_WORDS_GETTER("driver_bank.bank_card_front_attachment"));
	// Default bank card flag, 1 yes, 0 no
	API_DTO_FIELD_DEFAULT(Int8, default_flag, ZH_WORDS_GETTER("driver_bank.default_flag"));
	// Taxpayer information flag, 1 yes, 0 no
	API_DTO_FIELD_DEFAULT(Int8, taxpayer_flag, ZH_WORDS_GETTER("driver_bank.taxpayer_flag"));
	// Deleted flag, 1 yes, 0 no
	API_DTO_FIELD_DEFAULT(Int8, deleted_flag, ZH_WORDS_GETTER("driver_bank.deleted_flag"));
	// Creator primary key, it is filled by the service from the login identity
	API_DTO_FIELD_DEFAULT(Int64, create_user_id, ZH_WORDS_GETTER("driver_bank.create_user_id"));
	// Creator name
	API_DTO_FIELD_DEFAULT(String, create_user_name, ZH_WORDS_GETTER("driver_bank.create_user_name"));
	// Creator type
	API_DTO_FIELD_DEFAULT(Int8, create_user_type, ZH_WORDS_GETTER("driver_bank.create_user_type"));
	// Creator type description
	API_DTO_FIELD_DEFAULT(String, create_user_type_desc, ZH_WORDS_GETTER("driver_bank.create_user_type_desc"));

	// The payload of the login identity, it is filled by the controller
	CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);

public:
	// Validate the request body, an empty string means valid.
	std::string validate(bool isModify) const
	{
		if (isModify && (!bank_id || bank_id.getValue(0) <= 0))
			return "bank_id must be greater than 0.";
		if (!bank_type || bank_type->find_first_not_of(" \t\r\n") == std::string::npos)
			return "bank_type is required.";
		if (bank_type->size() > 100)
			return "bank_type must not exceed 100 characters.";
		if (!account_name || account_name->find_first_not_of(" \t\r\n") == std::string::npos)
			return "account_name is required.";
		if (account_name->size() > 100)
			return "account_name must not exceed 100 characters.";
		if (!bank_account || bank_account->find_first_not_of(" \t\r\n") == std::string::npos)
			return "bank_account is required.";
		const std::string account = bank_account.getValue({});
		if (account.size() < 8 || account.size() > 32 ||
			account.find_first_not_of("0123456789") != std::string::npos)
			return "bank_account must contain 8 to 32 digits.";
		if (!bank_branch_name ||
			bank_branch_name->find_first_not_of(" \t\r\n") == std::string::npos)
			return "bank_branch_name is required.";
		if (bank_branch_name->size() > 100)
			return "bank_branch_name must not exceed 100 characters.";
		if (bank_name && bank_name->size() > 100)
			return "bank_name must not exceed 100 characters.";
		if (bank_card_front_attachment && bank_card_front_attachment->size() > 255)
			return "bank_card_front_attachment must not exceed 255 characters.";
		if (default_flag && default_flag.getValue(0) != 0 && default_flag.getValue(0) != 1)
			return "default_flag must be 0 or 1.";
		if (taxpayer_flag && taxpayer_flag.getValue(0) != 0 && taxpayer_flag.getValue(0) != 1)
			return "taxpayer_flag must be 0 or 1.";
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BANK_CARD_EDIT_DTO_
