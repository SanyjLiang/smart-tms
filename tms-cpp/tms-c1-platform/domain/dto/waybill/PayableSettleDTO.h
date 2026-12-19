#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/11/20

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
#ifndef _PAYABLE_SETTLE_DTO_
#define _PAYABLE_SETTLE_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the payable settlement endpoint.
 * The client sends the receiving bank information together with the waybill id.
 */
class PayableSettleDTO : public oatpp::DTO
{
	DTO_INIT(PayableSettleDTO, DTO);
	// Waybill id, primary key of table t_waybill
	API_DTO_FIELD_REQUIRE(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"), true);
	// Receiving bank name
	API_DTO_FIELD_REQUIRE(String, bankName, ZH_WORDS_GETTER("waybill.field.bankName"), true);
	// Receiving account name
	API_DTO_FIELD_REQUIRE(String, accountName, ZH_WORDS_GETTER("waybill.field.accountName"), true);
	// Receiving bank account
	API_DTO_FIELD_REQUIRE(String, bankAccount, ZH_WORDS_GETTER("waybill.field.bankAccount"), true);
	// Remark, at most 140 characters
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("waybill.field.remarkLimit"));
public:
	// Return an empty string when the request body is valid
	std::string validate() const
	{
		if (!waybillId || waybillId.getValue(0) == 0)
		{
			return "waybillId invalidate.";
		}
		if (!bankName || bankName->empty() || bankName->size() > 100)
		{
			return "bankName invalidate.";
		}
		if (!accountName || accountName->empty() || accountName->size() > 100)
		{
			return "accountName invalidate.";
		}
		if (!bankAccount || bankAccount->empty() || bankAccount->size() > 100)
		{
			return "bankAccount invalidate.";
		}
		if (remark && remark->size() > 140)
		{
			return "remark invalidate.";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_PAYABLE_SETTLE_DTO_
