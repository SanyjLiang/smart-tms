#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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

#include "../../GlobalInclude.h"

#include <charconv>

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostCategoryQuery : public oatpp::DTO
{
	DTO_INIT(CarCostCategoryQuery, DTO);
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("car-cost-category.field.keywords"));
	API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("car-cost-category.field.costType"));
	API_DTO_FIELD_DEFAULT(Int32, payMode, ZH_WORDS_GETTER("car-cost-category.field.payMode"));

	bool parseFilters(const oatpp::String& requestedKeywords,
		const oatpp::String& requestedCostType,
		const oatpp::String& requestedPayMode)
	{
		if (requestedKeywords && !requestedKeywords->empty())
		{
			keywords = requestedKeywords;
		}
		const auto parseOptional = [](const oatpp::String& text, oatpp::Int32& target) {
			if (!text || text->empty())
				return true;
			v_int32 value = 0;
			const auto* begin = text->data();
			const auto* end = begin + text->size();
			const auto parsed = std::from_chars(begin, end, value);
			if (parsed.ec != std::errc{} || parsed.ptr != end)
				return false;
			target = value;
			return true;
		};
		return parseOptional(requestedCostType, costType) && parseOptional(requestedPayMode, payMode);
	}

	bool isValid() const
	{
		// 只校验关键字长度不超过 200 字符，费用类型和支付方式不能为负数
		if (keywords && keywords->size() > 200)
			return false;
		return (!costType || costType.getValue(0) >= 0) &&
		       (!payMode || payMode.getValue(0) >= 0);
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CAR_COST_CATEGORY_QUERY_
