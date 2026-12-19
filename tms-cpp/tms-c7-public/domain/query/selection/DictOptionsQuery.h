#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 16:45:00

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
#ifndef _DICT_OPTIONS_QUERY_
#define _DICT_OPTIONS_QUERY_

#include "../../GlobalInclude.h"
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query parameters for dictionary name list selection.
 */
class DictOptionsQuery : public oatpp::DTO
{
	DTO_INIT(DictOptionsQuery, DTO);

	static constexpr const char* DEFAULT_KEY_CODE = "vehicleType";

	// 字典类型编码（必填）
	DTO_FIELD(String, dictKeyCode) = DEFAULT_KEY_CODE;
	DTO_FIELD_INFO(dictKeyCode) {
		info->description = ZH_WORDS_GETTER("dict.field.keyCode");
		info->required = true;
	}

	// 字典项名称模糊筛选关键字（可选）
	DTO_FIELD(String, keyword) = "";
	DTO_FIELD_INFO(keyword) {
		info->description = ZH_WORDS_GETTER("dict.field.keyword");
		info->required = false;
	}

public:
	// 校验字典类型编码是否非空
	std::string validate() const
	{
		if (!dictKeyCode) {
			return ZH_WORDS_GETTER("selection.error.dict-key-code");
		}
		const std::string raw = dictKeyCode.getValue("");
		bool hasNonSpace = false;
		for (char ch : raw) {
			if (!std::isspace(static_cast<unsigned char>(ch))) {
				hasNonSpace = true;
				break;
			}
		}
		if (!hasNonSpace) {
			return ZH_WORDS_GETTER("selection.error.dict-key-code");
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICT_OPTIONS_QUERY_
