#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: serendipity
 @Date: 2026/11/20 10:00:00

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
#ifndef _COST_CATEGORY_DTO_
#define _COST_CATEGORY_DTO_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CostCategoryDTO : public oatpp::DTO
{
    DTO_INIT(CostCategoryDTO, DTO);
    DTO_FIELD(Int64, categoryId);
    DTO_FIELD_INFO(categoryId) {
        info->description = ZH_WORDS_GETTER("cost_category.field.category_id");
        info->required = true;
    }
    DTO_FIELD(Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->description = ZH_WORDS_GETTER("cost_category.field.cost_type");
        info->required = true;
    }
    DTO_FIELD(String, categoryName);
    DTO_FIELD_INFO(categoryName) {
        info->description = ZH_WORDS_GETTER("cost_category.field.category_name");
        info->required = true;
    }
    DTO_FIELD(Int32, payMode);
    DTO_FIELD_INFO(payMode) {
        info->description = ZH_WORDS_GETTER("cost_category.field.cost_type");
        info->required = false;
    }
    DTO_FIELD(Int32, sort);
    DTO_FIELD_INFO(sort) {
        info->description = ZH_WORDS_GETTER("cost_category.field.category_name");
        info->required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_COST_CATEGORY_DTO_