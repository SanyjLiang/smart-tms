#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/22 12:56:45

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
#ifndef _PAYABLE_SETTLEMENT_DTO_
#define _PAYABLE_SETTLEMENT_DTO_

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the endpoint "payable settlement".
 * The fields are exactly the fields of the settlement form:
 * receiving bank, account name, bank account and remark.
 */
class PayableSettlementDTO : public oatpp::DTO
{
	DTO_INIT(PayableSettlementDTO, DTO);

	// Waybill id, primary key of table t_waybill
	DTO_FIELD(UInt64, waybillId) = 1900000000000000001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
		info->required = true;
	}

	// Receiving bank, column bank_name of table t_driver_bank
	DTO_FIELD(String, bankName) = ZH_WORDS_GETTER("waybill.example.bankName");
	DTO_FIELD_INFO(bankName) {
		info->description = ZH_WORDS_GETTER("waybill.field.receiveBankName");
		info->required = true;
	}

	// Account name, column account_name of table t_driver_bank
	DTO_FIELD(String, accountName) = ZH_WORDS_GETTER("waybill.example.accountName");
	DTO_FIELD_INFO(accountName) {
		info->description = ZH_WORDS_GETTER("waybill.field.accountName");
		info->required = true;
	}

	// Bank account, column bank_account of table t_driver_bank
	DTO_FIELD(String, bankAccount) = "6222021234567890123";
	DTO_FIELD_INFO(bankAccount) {
		info->description = ZH_WORDS_GETTER("waybill.field.bankAccount");
		info->required = true;
	}

	// Remark, at most 140 characters
	DTO_FIELD(String, remark) = "";
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("waybill.field.remarkLimit");
	}
public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		if (!waybillId || waybillId.getValue(0) == 0)
			return "waybillId invalidate.";
		if (!bankName || bankName->empty() || bankName->size() > 100)
			return "bankName invalidate.";
		if (!accountName || accountName->empty() || accountName->size() > 100)
			return "accountName invalidate.";
		if (!bankAccount || bankAccount->empty() || bankAccount->size() > 100)
			return "bankAccount invalidate.";
		if (remark && remark->size() > 140)
			return "remark invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_PAYABLE_SETTLEMENT_DTO_
