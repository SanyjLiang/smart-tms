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
*/#ifndef _MODIFY_LEAD_SEAL_VO_
#define _MODIFY_LEAD_SEAL_VO_

#include "domain/vo/BaseJsonVO.h"
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response data of the endpoint "modify lead seal number", it follows
 * the c8 contract: waybillId, leadSealNumber and updateTime.
 */
class ModifyLeadSealVO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealVO, DTO);
	// Waybill ID
	DTO_FIELD(Int64, waybillId) = 1001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill-seal-number.field.waybill_id");
	}
	// Lead seal number after the modification
	DTO_FIELD(String, leadSealNumber) = "";
	DTO_FIELD_INFO(leadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill-seal-number.field.lead_seal_number");
	}
	// Update time
	DTO_FIELD(String, updateTime) = "";
	DTO_FIELD_INFO(updateTime) {
		info->description = ZH_WORDS_GETTER("waybill-seal-number.field.lead_seal_number");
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