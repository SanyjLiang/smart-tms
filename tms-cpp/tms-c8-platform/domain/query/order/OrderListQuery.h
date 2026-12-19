#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
#ifndef _ORDER_LIST_QUERY_H_
#define _ORDER_LIST_QUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Order list query.
 * Inherits pageIndex and pageSize from PageQuery; every filter is optional and an
 * empty filter leaves the matching condition unrestricted.
 */
class OrderListQuery : public PageQuery
{
	DTO_INIT(OrderListQuery, PageQuery);

	// Order number or shipper short name, matched by containment
	API_DTO_FIELD_REQUIRE(String, orderKeyword, ZH_WORDS_GETTER("order.list-field.orderKeyword"), false);

	// Transport type codes of t_order.business_type_code, comma separated without spaces
	API_DTO_FIELD_REQUIRE(String, transportTypes, ZH_WORDS_GETTER("order.list-field.transportTypes"), false);

	// Order status codes of t_order.status, comma separated without spaces
	API_DTO_FIELD_REQUIRE(String, statuses, ZH_WORDS_GETTER("order.list-field.statuses"), false);

	// One creation date in yyyy-MM-dd form, compared with t_order.create_time
	API_DTO_FIELD_REQUIRE(String, createdDate, ZH_WORDS_GETTER("order.list-field.createdDate"), false);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ORDER_LIST_QUERY_H_
