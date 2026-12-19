#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#ifndef _MODIFY_LEAD_SEAL_VO_
#define _MODIFY_LEAD_SEAL_VO_

#include "domain/vo/JsonVO.h"
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response data of the endpoint "modify lead seal number".
 */
class ModifyLeadSealVO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealVO, DTO);

	// Waybill ID
	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybillId");
	}

	// Lead seal number after modification
	DTO_FIELD(String, leadSealNumber) = "";
	DTO_FIELD_INFO(leadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.leadSealNumber");
	}

	// Update time
	DTO_FIELD(String, updateTime) = "";
	DTO_FIELD_INFO(updateTime) {
		info->description = ZH_WORDS_GETTER("waybill.field.updateTime");
	}
};

/**
 * Json response of the endpoint "modify lead seal number".
 */
class ModifyLeadSealJsonVO : public JsonVO<ModifyLeadSealVO::Wrapper>
{
	DTO_INIT(ModifyLeadSealJsonVO, JsonVO<ModifyLeadSealVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_MODIFY_LEAD_SEAL_VO_
