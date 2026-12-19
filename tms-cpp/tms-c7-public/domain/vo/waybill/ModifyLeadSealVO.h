#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/23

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
#ifndef _MODIFY_LEAD_SEAL_VO_H_
#define _MODIFY_LEAD_SEAL_VO_H_

#include "domain/vo/JsonVO.h"
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 修改铅封号响应数据
 */
class ModifyLeadSealVO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealVO, DTO);

	// 运单编号
	DTO_FIELD(UInt64, waybillId) = 10001;
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill-id");
	}

	// 修改后的铅封号
	DTO_FIELD(String, leadSealNumber) = "";
	DTO_FIELD_INFO(leadSealNumber) {
		info->description = ZH_WORDS_GETTER("waybill.field.lead-seal-number");
	}

	// 更新时间
	DTO_FIELD(String, updateTime) = "";
	DTO_FIELD_INFO(updateTime) {
		info->description = ZH_WORDS_GETTER("waybill.field.update-time");
	}
};

/**
 * 修改铅封号 JSON 响应包装
 */
class ModifyLeadSealJsonVO : public JsonVO<ModifyLeadSealVO::Wrapper>
{
	DTO_INIT(ModifyLeadSealJsonVO, JsonVO<ModifyLeadSealVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_MODIFY_LEAD_SEAL_VO_H_
