#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/21 21:29:29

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
#ifndef _CANCEL_WAYBILL_VO_
#define _CANCEL_WAYBILL_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response data of the endpoint "cancel waybill".
 * Every field has a sample value, so the Swagger document is able to show
 * a complete response example without any business logic.
 */
class CancelWaybillVO : public oatpp::DTO
{
	DTO_INIT(CancelWaybillVO, DTO);

	// Waybill id
	DTO_FIELD(UInt64, waybillId) = 1900000000000000001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
	}

	// Waybill number, column waybill_number of table t_waybill
	DTO_FIELD(String, waybillNumber) = "TYD202611210001";
	DTO_FIELD_INFO(waybillNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillNumber");
	}

	// Waybill status after the operation, 50 means cancelled
	DTO_FIELD(Int32, waybillStatus) = 50;
	DTO_FIELD_INFO(waybillStatus) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillStatus");
	}
};

/**
 * Json response of the endpoint "cancel waybill".
 */
class CancelWaybillJsonVO : public JsonVO<CancelWaybillVO::Wrapper>
{
	DTO_INIT(CancelWaybillJsonVO, JsonVO<CancelWaybillVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CANCEL_WAYBILL_VO_
