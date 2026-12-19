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
#ifndef _DRIVER_NAME_QUERY_
#define _DRIVER_NAME_QUERY_

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the driver name list (name or phone + paging).
 * The pageIndex and pageSize fields are inherited from PageQuery.
 *
 * The two conditions are independent and both are optional, the mobile
 * picker fills one of them at a time: the search box of the picker is
 * used for the name, the phone condition is kept for the platform pages.
 */
class DriverNameQuery : public PageQuery
{
	DTO_INIT(DriverNameQuery, PageQuery);
	// Driver name keyword, fuzzy match, empty means no filter
	DTO_FIELD(String, driverName) = "";
	DTO_FIELD_INFO(driverName) {
		info->description = ZH_WORDS_GETTER("common.field.name-like");
		info->required = false;
	}
	// Driver phone keyword, fuzzy match, empty means no filter
	DTO_FIELD(String, telephone) = "";
	DTO_FIELD_INFO(telephone) {
		info->description = ZH_WORDS_GETTER("common.field.phone-like");
		info->required = false;
	}
public:
	// Validate the query, an empty string means valid.
	std::string validate() const
	{
		if (!pageIndex || pageIndex.getValue(0) == 0)
			return "pageIndex must be greater than 0.";
		if (!pageSize || pageSize.getValue(0) == 0 || pageSize.getValue(0) > 100)
			return "pageSize must be between 1 and 100.";
		if (driverName && driverName->size() > 50)
			return "driverName must not exceed 50 characters.";
		if (telephone && !telephone->empty())
		{
			const std::string value = telephone.getValue({});
			if (value.size() > 20 || value.find_first_not_of("0123456789") != std::string::npos)
				return "phone must contain digits only and not exceed 20 characters.";
		}
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_NAME_QUERY_
