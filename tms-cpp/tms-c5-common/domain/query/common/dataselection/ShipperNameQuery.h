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
#ifndef _SHIPPER_NAME_QUERY_
#define _SHIPPER_NAME_QUERY_

#include "domain/GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query object of the shipper name list (fuzzy name + paging).
 * The pageIndex and pageSize fields are inherited from PageQuery.
 *
 * The enterprise scope and the deleted or disabled flag are not part
 * of the request: they are taken from the login identity and applied
 * by the dao layer.
 */
class ShipperNameQuery : public PageQuery
{
	DTO_INIT(ShipperNameQuery, PageQuery);
	// Shipper name keyword, fuzzy match, empty means no filter.
	// The field name follows the c8 contract, where the name column is consignor.
	DTO_FIELD(String, consignor) = "";
	DTO_FIELD_INFO(consignor) {
		info->description = ZH_WORDS_GETTER("common.field.name-like");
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
		if (consignor && consignor->size() > 50)
			return "consignor must not exceed 50 characters.";
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)
#endif // !_SHIPPER_NAME_QUERY_
