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
#ifndef _DICT_NAME_QUERY_
#define _DICT_NAME_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Dictionary name list query, the result is not paged.
 * dictKeyCode selects the dictionary, keyword filters the value name.
 */
class DictNameQuery : public oatpp::DTO
{
	DTO_INIT(DictNameQuery, DTO);

	// Dictionary key code, for example waybill_status
	API_DTO_FIELD(String, dictKeyCode, ZH_WORDS_GETTER("data-selection.field.dictKeyCode"), true, "waybill_status");
	// Dictionary value name, matched by containment
	API_DTO_FIELD(String, keyword, ZH_WORDS_GETTER("data-selection.field.keyword"), false, "");
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICT_NAME_QUERY_
