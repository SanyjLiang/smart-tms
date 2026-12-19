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
#ifndef _AREA_CHILDREN_QUERY_
#define _AREA_CHILDREN_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the area children list.
 * parentCode is the area code whose direct children are required, 0 means the top level.
 */
class AreaChildrenQuery : public oatpp::DTO
{
    DTO_INIT(AreaChildrenQuery, DTO);
    // Optional area name, matched by fuzzy search
    DTO_FIELD(String, areaName);
    DTO_FIELD_INFO(areaName) {
        info->description = ZH_WORDS_GETTER("data_selection.field.area_name");
    }
    // Parent area code, 0 means the top level
    DTO_FIELD(String, parentCode) = "0";
    DTO_FIELD_INFO(parentCode) {
        info->description = ZH_WORDS_GETTER("data_selection.field.parent_code");
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_AREA_CHILDREN_QUERY_
