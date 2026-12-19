#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 22:50:00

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
#ifndef _DICT_OPTION_DTO_
#define _DICT_OPTION_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Dictionary option item returned by dictionary name selection.
 */
class DictOptionDTO : public oatpp::DTO
{
	DTO_INIT(DictOptionDTO, DTO);

	// 字典项唯一标识
	DTO_FIELD(UInt64, dictValueId);
	DTO_FIELD_INFO(dictValueId) {
		info->description = ZH_WORDS_GETTER("dict.field.dictValueId");
	}

	// 字典项编码
	DTO_FIELD(String, valueCode);
	DTO_FIELD_INFO(valueCode) {
		info->description = ZH_WORDS_GETTER("dict.field.valueCode");
	}

	// 字典项名称
	DTO_FIELD(String, valueName);
	DTO_FIELD_INFO(valueName) {
		info->description = ZH_WORDS_GETTER("dict.field.valueName");
	}

	// 排序号
	DTO_FIELD(Int32, sort);
	DTO_FIELD_INFO(sort) {
		info->description = ZH_WORDS_GETTER("dict.field.sort");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICT_OPTION_DTO_
