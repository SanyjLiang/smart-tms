#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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
#ifndef _OIL_CARD_NAME_VO_H_
#define _OIL_CARD_NAME_VO_H_

#include "../../GlobalInclude.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Oil card name list item view object.
 */
class OilCardNameVO : public oatpp::DTO
{
	DTO_INIT(OilCardNameVO, DTO);
	// Oil card ID
	DTO_FIELD(UInt64, oilCardId) = 1001;
	DTO_FIELD_INFO(oilCardId) {
		info->description = ZH_WORDS_GETTER("data-selection.field.oilCardId");
	}
	// Oil card number
	DTO_FIELD(String, oilCardNo) = "100023450001";
	DTO_FIELD_INFO(oilCardNo) {
		info->description = ZH_WORDS_GETTER("data-selection.field.oilCardNo");
	}
};

/**
 * Oil card name list response wrapper.
 */
class OilCardNameListVO : public JsonVO<oatpp::List<OilCardNameVO::Wrapper>>
{
	DTO_INIT(OilCardNameListVO, JsonVO<oatpp::List<OilCardNameVO::Wrapper>>);
public:
	// Instantiate the data list in constructor
	OilCardNameListVO() {
		this->data = {};
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OIL_CARD_NAME_VO_H_
