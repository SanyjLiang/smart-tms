#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/20 20:35:00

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
#ifndef _DICT_OPTION_QUERY_
#define _DICT_OPTION_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the dictionary name list.
 * dictKeyCode is the code of the dictionary key, for example waybill_status.
 */
class DictOptionQuery : public oatpp::DTO
{
    DTO_INIT(DictOptionQuery, DTO);
    // Dictionary key code, required
    DTO_FIELD(String, dictKeyCode);
    DTO_FIELD_INFO(dictKeyCode) {
        info->description = ZH_WORDS_GETTER("data_selection.field.dict_key_code");
        info->required = true;
    }
    // Optional keyword matched against the dictionary item name
    DTO_FIELD(String, keyword);
    DTO_FIELD_INFO(keyword) {
        info->description = ZH_WORDS_GETTER("data_selection.field.keyword");
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DICT_OPTION_QUERY_
