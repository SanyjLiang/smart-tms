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
#ifndef _AREA_NAME_DTO_
#define _AREA_NAME_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Area name data object, mapped from the t_area table.
 * One row is one direct child area of the requested parent, used to render
 * the cascading region picker.
 */
class AreaNameDTO : public oatpp::DTO
{
    DTO_INIT(AreaNameDTO, DTO);
    // Area code, the id submitted to query the next level
    DTO_FIELD(String, areaCode);
    DTO_FIELD_INFO(areaCode) {
        info->description = ZH_WORDS_GETTER("data_selection.field.area_code");
        info->required = true;
    }
    // Area name shown by the form
    DTO_FIELD(String, areaName);
    DTO_FIELD_INFO(areaName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.area_name");
        info->required = true;
    }
    // Number of direct children of this area, 0 means the area is a leaf
    DTO_FIELD(Int32, subCount);
    DTO_FIELD_INFO(subCount) {
        info->description = ZH_WORDS_GETTER("data_selection.field.sub_count");
        info->required = true;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_AREA_NAME_DTO_
