#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 13:55:00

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
#ifndef _CAR_COST_CATEGORY_QUERY_
#define _CAR_COST_CATEGORY_QUERY_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query model for in-transit cost categories.
 */
class CarCostCategoryQuery : public oatpp::DTO
{
	DTO_INIT(CarCostCategoryQuery, DTO);

	// Keyword of the category name
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("data-selection.field.keywords"));
	// Cost type
	API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("data-selection.field.costType"));
	// Payment mode
	API_DTO_FIELD_DEFAULT(Int32, payMode, ZH_WORDS_GETTER("data-selection.field.payMode"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_CATEGORY_QUERY_
