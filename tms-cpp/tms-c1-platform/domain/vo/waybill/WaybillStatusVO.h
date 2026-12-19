#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/12/13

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
#ifndef _WAYBILL_STATUS_VO_
#define _WAYBILL_STATUS_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Response data of the cancel waybill endpoint
class WaybillVoidVO : public oatpp::DTO
{
	DTO_INIT(WaybillVoidVO, DTO);
	// Waybill id
	API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Waybill number
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
	// Waybill status after the operation, 50 means cancelled
	API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
};

// Json response of the cancel waybill endpoint
class WaybillVoidJsonVO : public JsonVO<WaybillVoidVO::Wrapper>
{
	DTO_INIT(WaybillVoidJsonVO, JsonVO<WaybillVoidVO::Wrapper>);
};

// Response data of the payable settlement endpoint
class PayableSettleVO : public oatpp::DTO
{
	DTO_INIT(PayableSettleVO, DTO);
	// Waybill id
	API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Waybill number
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
	// Payable cash amount of the settlement
	API_DTO_FIELD_DEFAULT(Float64, payableAmount, ZH_WORDS_GETTER("waybill.field.payableAmount"));
	// Receiving bank name
	API_DTO_FIELD_DEFAULT(String, bankName, ZH_WORDS_GETTER("waybill.field.bankName"));
	// Receiving account name
	API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("waybill.field.accountName"));
	// Receiving bank account
	API_DTO_FIELD_DEFAULT(String, bankAccount, ZH_WORDS_GETTER("waybill.field.bankAccount"));
	// Payable settlement status, 1 means paid
	API_DTO_FIELD_DEFAULT(Int32, payStatus, ZH_WORDS_GETTER("waybill.field.payStatus"));
	// Payable settlement status name
	API_DTO_FIELD_DEFAULT(String, payStatusName, ZH_WORDS_GETTER("waybill.field.payStatusName"));
};

// Json response of the payable settlement endpoint
class PayableSettleJsonVO : public JsonVO<PayableSettleVO::Wrapper>
{
	DTO_INIT(PayableSettleJsonVO, JsonVO<PayableSettleVO::Wrapper>);
};

// Response data of the oil card recharge endpoint
class FuelRechargeVO : public oatpp::DTO
{
	DTO_INIT(FuelRechargeVO, DTO);
	// Recharge application id
	API_DTO_FIELD_DEFAULT(UInt64, rechargeApplyId, ZH_WORDS_GETTER("waybill.field.rechargeApplyId"));
	// Recharge application number
	API_DTO_FIELD_DEFAULT(String, rechargeApplyNo, ZH_WORDS_GETTER("waybill.field.rechargeApplyNo"));
	// Waybill id
	API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Waybill number
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
	// Oil card number that receives the money
	API_DTO_FIELD_DEFAULT(String, oilCardNo, ZH_WORDS_GETTER("waybill.field.oilCardNo"));
	// Recharge amount
	API_DTO_FIELD_DEFAULT(Float64, amount, ZH_WORDS_GETTER("waybill.field.amount"));
	// Audit status of the recharge application, 1 means waiting for approval
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("waybill.field.auditStatus"));
	// Audit status name
	API_DTO_FIELD_DEFAULT(String, auditStatusName, ZH_WORDS_GETTER("waybill.field.auditStatusName"));
};

// Json response of the oil card recharge endpoint
class FuelRechargeJsonVO : public JsonVO<FuelRechargeVO::Wrapper>
{
	DTO_INIT(FuelRechargeJsonVO, JsonVO<FuelRechargeVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_STATUS_VO_
