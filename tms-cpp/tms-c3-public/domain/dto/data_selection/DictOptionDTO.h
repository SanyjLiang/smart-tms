#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/28 04:30:00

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
 * Option data object of the data dictionary, one row is one selectable item
 * of a dictionary key and feeds the dropdown list of the business forms.
 */
class DictOptionDTO : public oatpp::DTO
{
    DTO_INIT(DictOptionDTO, DTO);
    // Dictionary value id
    DTO_FIELD(UInt64, dictValueId);
    DTO_FIELD_INFO(dictValueId) {
        info->required = true;
        info->description = ZH_WORDS_GETTER("data_selection.field.dict_value_id");
    }
    // Option code submitted by the form, mapped from value_code
    DTO_FIELD(String, valueCode);
    DTO_FIELD_INFO(valueCode) {
        info->required = true;
        info->description = ZH_WORDS_GETTER("data_selection.field.value_code");
    }
    // Option name displayed by the form, mapped from value_name
    DTO_FIELD(String, valueName);
    DTO_FIELD_INFO(valueName) {
        info->required = true;
        info->description = ZH_WORDS_GETTER("data_selection.field.value_name");
    }
    // Sort number inside one dictionary key
    DTO_FIELD(Int32, sort);
    DTO_FIELD_INFO(sort) {
        info->required = true;
        info->description = ZH_WORDS_GETTER("data_selection.field.sort");
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DICT_OPTION_DTO_
