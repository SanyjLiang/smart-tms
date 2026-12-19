#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 16:45:00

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

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Paginated query parameters for shipper name list selection.
 */
class ShipperNameQuery : public PageQuery
{
	DTO_INIT(ShipperNameQuery, PageQuery);

	// 托运方名称筛选关键字（可选，模糊匹配）
	DTO_FIELD(String, consignor) = "";
	DTO_FIELD_INFO(consignor) {
		info->description = ZH_WORDS_GETTER("shipper.field.consignor");
		info->required = false;
	}

public:
	// Validate pagination parameters
	std::string validate() const
	{
		if (!pageIndex || !pageSize || pageIndex.getValue(0) == 0 || pageSize.getValue(0) == 0) {
			return ZH_WORDS_GETTER("selection.error.pagination");
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SHIPPER_NAME_QUERY_
