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
#ifndef _DICT_VALUE_DTO_
#define _DICT_VALUE_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One dictionary value of the dictionary name list.
 */
class DictValueDTO : public oatpp::DTO
{
	DTO_INIT(DictValueDTO, DTO);

	// Dictionary value ID
	API_DTO_FIELD_REQUIRE(UInt64, dictValueId, ZH_WORDS_GETTER("data-selection.field.dictValueId"), true);
	// Dictionary value code
	API_DTO_FIELD_REQUIRE(String, valueCode, ZH_WORDS_GETTER("data-selection.field.valueCode"), true);
	// Dictionary value name
	API_DTO_FIELD_REQUIRE(String, valueName, ZH_WORDS_GETTER("data-selection.field.valueName"), true);
	// Sort number
	API_DTO_FIELD_REQUIRE(Int32, sort, ZH_WORDS_GETTER("data-selection.field.sort"), true);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICT_VALUE_DTO_
