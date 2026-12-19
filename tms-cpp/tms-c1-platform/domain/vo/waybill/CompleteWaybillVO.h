#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/21 17:45:38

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
#ifndef _COMPLETE_WAYBILL_VO_
#define _COMPLETE_WAYBILL_VO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response data of the endpoint "complete waybill".
 * Every field has a sample value, so the Swagger document is able to show
 * a complete response example without any business logic.
 */
class CompleteWaybillVO : public oatpp::DTO
{
	DTO_INIT(CompleteWaybillVO, DTO);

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

	// Waybill status after the operation, 30 means transport completed
	DTO_FIELD(Int32, waybillStatus) = 30;
	DTO_FIELD_INFO(waybillStatus) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillStatus");
	}

	// Complete time written back to the waybill
	DTO_FIELD(String, completeTime) = "2026-11-21 17:45:38";
	DTO_FIELD_INFO(completeTime) {
		info->description = ZH_WORDS_GETTER("waybill.field.completeTime");
	}
};

/**
 * Json response of the endpoint "complete waybill".
 */
class CompleteWaybillJsonVO : public JsonVO<CompleteWaybillVO::Wrapper>
{
	DTO_INIT(CompleteWaybillJsonVO, JsonVO<CompleteWaybillVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_COMPLETE_WAYBILL_VO_
