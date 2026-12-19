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
#ifndef _PAYABLE_SETTLEMENT_VO_
#define _PAYABLE_SETTLEMENT_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response data of the endpoint "payable settlement".
 * After the settlement is submitted the waybill is no longer pending for
 * payment, so payStatus is 1 (paid).
 * Every field has a sample value, so the Swagger document is able to show
 * a complete response example without any business logic.
 */
class PayableSettlementVO : public oatpp::DTO
{
	DTO_INIT(PayableSettlementVO, DTO);

	// Waybill id
	DTO_FIELD(UInt64, waybillId) = 1900000000000000001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
	}

	// Waybill number, column waybill_number of table t_waybill
	DTO_FIELD(String, waybillNumber) = "TYD202610210008";
	DTO_FIELD_INFO(waybillNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillNumber");
	}

	// Payable amount, oil card cost is excluded from the settlement
	DTO_FIELD(Float64, payableAmount) = 600.0000;
	DTO_FIELD_INFO(payableAmount) {
		info->description = ZH_WORDS_GETTER("waybill.field.payableAmount");
	}

	// Receiving bank
	DTO_FIELD(String, bankName) = ZH_WORDS_GETTER("waybill.example.bankName");
	DTO_FIELD_INFO(bankName) {
		info->description = ZH_WORDS_GETTER("waybill.field.receiveBankName");
	}

	// Account name
	DTO_FIELD(String, accountName) = ZH_WORDS_GETTER("waybill.example.accountName");
	DTO_FIELD_INFO(accountName) {
		info->description = ZH_WORDS_GETTER("waybill.field.accountName");
	}

	// Bank account
	DTO_FIELD(String, bankAccount) = "6222021234567890123";
	DTO_FIELD_INFO(bankAccount) {
		info->description = ZH_WORDS_GETTER("waybill.field.bankAccount");
	}

	// Payable settlement status, 1 means paid
	DTO_FIELD(Int32, payStatus) = 1;
	DTO_FIELD_INFO(payStatus) {
		info->description = ZH_WORDS_GETTER("waybill.field.payStatus");
	}

	// Payable settlement status name, so the client does not need to map the code
	DTO_FIELD(String, payStatusName) = ZH_WORDS_GETTER("waybill.example.payStatusName");
	DTO_FIELD_INFO(payStatusName) {
		info->description = ZH_WORDS_GETTER("waybill.field.payStatusName");
	}
};

/**
 * Json response of the endpoint "payable settlement".
 */
class PayableSettlementJsonVO : public JsonVO<PayableSettlementVO::Wrapper>
{
	DTO_INIT(PayableSettlementJsonVO, JsonVO<PayableSettlementVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_PAYABLE_SETTLEMENT_VO_
