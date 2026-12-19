#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/22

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
#ifndef _DICTIONARY_VALUE_QUERY_H_
#define _DICTIONARY_VALUE_QUERY_H_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
class DictionaryValueQuery : public oatpp::DTO {
    DTO_INIT(DictionaryValueQuery, DTO);
    DTO_FIELD(String, dictKeyCode);
    DTO_FIELD_INFO(dictKeyCode) {
        info->description = ZH_WORDS_GETTER("data-selection.field.key-code");
        info->required = true;
    }
    API_DTO_FIELD(String, keyword, ZH_WORDS_GETTER("data-selection.field.keyword"), false, "");
};
#include OATPP_CODEGEN_END(DTO)
#endif // _DICTIONARY_VALUE_QUERY_H_
