/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
 @Date: 2026/11/28

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/#ifndef _DICT_NAME_QUERY_
#define _DICT_NAME_QUERY_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the dictionary value name list.
 *
 * dictKeyCode selects the dictionary, for example vehicle_type. An empty
 * value returns the values of every dictionary, which keeps the old
 * behaviour of the mobile dictionary picker. The keyword filters the value
 * name by containment.
 */
class DictNameQuery : public oatpp::DTO
{
	DTO_INIT(DictNameQuery, DTO);
	// Dictionary key code, empty means every dictionary
	DTO_FIELD(String, dictKeyCode) = "";
	DTO_FIELD_INFO(dictKeyCode) {
		info->description = ZH_WORDS_GETTER("dictionary-name.field.key_code");
		info->required = false;
	}
	// Dictionary value name keyword, fuzzy match, empty means no filter
	DTO_FIELD(String, keyword) = "";
	DTO_FIELD_INFO(keyword) {
		info->description = ZH_WORDS_GETTER("dictionary-name.field.valueName");
		info->required = false;
	}
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		if (dictKeyCode && dictKeyCode->size() > 50)
			return "dictKeyCode must not exceed 50 characters.";
		if (keyword && keyword->size() > 50)
			return "keyword must not exceed 50 characters.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICT_NAME_QUERY_