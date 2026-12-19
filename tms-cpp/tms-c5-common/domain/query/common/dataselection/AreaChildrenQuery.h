#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: T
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
#ifndef _AREA_CHILDREN_QUERY_
#define _AREA_CHILDREN_QUERY_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the child area list.
 *
 * t_area.area_code is an int unsigned column and the top level area
 * has no parent, its code is written as 0. The code is transferred as
 * a decimal string so that the mobile client never loses precision.
 *
 * The area tree has three levels: province, city and district. The
 * mobile region picker asks the province list with parentCode = 0,
 * then it asks the children of the selected area level by level.
 */
class AreaChildrenQuery : public oatpp::DTO
{
	DTO_INIT(AreaChildrenQuery, DTO);
	// Parent area code, 0 stands for the top level provinces
	DTO_FIELD(String, parentCode) = "0";
	DTO_FIELD_INFO(parentCode) {
		info->description = ZH_WORDS_GETTER("common.field.parent-code");
		info->required = false;
	}
	// Area name keyword, fuzzy match, empty means no filter
	DTO_FIELD(String, areaName) = "";
	DTO_FIELD_INFO(areaName) {
		info->description = ZH_WORDS_GETTER("common.field.area-name");
		info->required = false;
	}
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		if (!parentCode || parentCode->empty())
			return "parentCode is required.";
		const std::string value = parentCode.getValue({});
		if (value.size() > 10 || value.find_first_not_of("0123456789") != std::string::npos)
			return "parentCode must be a decimal area code.";
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_AREA_CHILDREN_QUERY_
