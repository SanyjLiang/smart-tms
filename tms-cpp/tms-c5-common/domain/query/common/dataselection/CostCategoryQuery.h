#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
*/
#ifndef _COST_CATEGORY_QUERY_
#define _COST_CATEGORY_QUERY_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CostCategoryQuery : public oatpp::DTO
{
    DTO_INIT(CostCategoryQuery, DTO);
    // Keyword of the category name, fuzzy match, empty means no filter
    DTO_FIELD(String, keywords);
    DTO_FIELD_INFO(keywords) {
        info->description = ZH_WORDS_GETTER("cost_category.field.category_name");
        info->required = false;
    }
    // Cost type: 10 cash, 20 fuel, 30 ETC, 40 urea, 0 means no filter
    DTO_FIELD(Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->description = ZH_WORDS_GETTER("cost_category.field.cost_type");
        info->required = false;
    }
    // Payment mode: -1 no filter, 0 not paid in advance, 1 paid in advance
    DTO_FIELD(Int32, payMode);
    DTO_FIELD_INFO(payMode) {
        info->description = ZH_WORDS_GETTER("cost_category.field.cost_type");
        info->required = false;
    }
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		const int32_t type = costType.getValue(0);
		if (type != 0 && type != 10 && type != 20 && type != 30 && type != 40)
			return "costType must be 0, 10, 20, 30 or 40.";
		const int32_t mode = payMode.getValue(-1);
		if (mode != -1 && mode != 0 && mode != 1)
			return "payMode must be -1, 0 or 1.";
		if (keywords && keywords->size() > 50)
			return "keywords must not exceed 50 characters.";
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_COST_CATEGORY_QUERY_
