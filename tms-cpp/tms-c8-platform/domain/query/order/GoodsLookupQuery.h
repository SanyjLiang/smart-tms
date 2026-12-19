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
#ifndef _GOODS_LOOKUP_QUERY_H_
#define _GOODS_LOOKUP_QUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Goods name lookup query.
 * Inherits pageIndex and pageSize from PageQuery; an empty goodsKeyword returns all goods.
 */
class GoodsLookupQuery : public PageQuery
{
	DTO_INIT(GoodsLookupQuery, PageQuery);

	// Goods name, matched by containment
	API_DTO_FIELD_REQUIRE(String, goodsKeyword, ZH_WORDS_GETTER("order.list-field.goodsKeyword"), false);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_GOODS_LOOKUP_QUERY_H_
