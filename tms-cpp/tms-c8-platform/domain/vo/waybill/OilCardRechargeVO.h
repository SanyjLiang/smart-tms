#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/22 14:13:24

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
#ifndef _OIL_CARD_RECHARGE_VO_
#define _OIL_CARD_RECHARGE_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response data of the endpoint "oil card recharge".
 * A recharge application is created for the waybill, so the response returns
 * the application number and its audit status.
 * Every field has a sample value, so the Swagger document is able to show
 * a complete response example without any business logic.
 */
class OilCardRechargeVO : public oatpp::DTO
{
	DTO_INIT(OilCardRechargeVO, DTO);

	// Recharge application id, primary key of table t_waybill_oil_card_recharge_apply
	DTO_FIELD(UInt64, rechargeApplyId) = 1900000000000000301;
	DTO_FIELD_INFO(rechargeApplyId) {
		info->description = ZH_WORDS_GETTER("waybill.field.rechargeApplyId");
	}

	// Recharge application number, column recharge_apply_no
	DTO_FIELD(String, rechargeApplyNo) = "TYKCZ202611220001";
	DTO_FIELD_INFO(rechargeApplyNo) {
		info->description = ZH_WORDS_GETTER("waybill.field.rechargeApplyNo");
	}

	// Waybill id
	DTO_FIELD(UInt64, waybillId) = 1900000000000000001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
	}

	// Waybill number
	DTO_FIELD(String, waybillNumber) = "TYD202610200007";
	DTO_FIELD_INFO(waybillNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillNumber");
	}

	// Oil card number that receives the money, column oil_card_no
	DTO_FIELD(String, oilCardNo) = "27831928293101";
	DTO_FIELD_INFO(oilCardNo) {
		info->description = ZH_WORDS_GETTER("waybill.field.oilCardNo");
	}

	// Recharge amount, it comes from the oil card cost items of the waybill
	DTO_FIELD(Float64, amount) = 500.0000;
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("waybill.field.amount");
	}

	// Audit status of the recharge application, 1 means waiting for approval
	DTO_FIELD(Int32, auditStatus) = 1;
	DTO_FIELD_INFO(auditStatus) {
		info->description = ZH_WORDS_GETTER("waybill.field.auditStatus");
	}

	// Audit status name, so the client does not need to map the code
	DTO_FIELD(String, auditStatusName) = ZH_WORDS_GETTER("waybill.example.auditStatusName");
	DTO_FIELD_INFO(auditStatusName) {
		info->description = ZH_WORDS_GETTER("waybill.field.auditStatusName");
	}
};

/**
 * Json response of the endpoint "oil card recharge".
 */
class OilCardRechargeJsonVO : public JsonVO<OilCardRechargeVO::Wrapper>
{
	DTO_INIT(OilCardRechargeJsonVO, JsonVO<OilCardRechargeVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_OIL_CARD_RECHARGE_VO_
