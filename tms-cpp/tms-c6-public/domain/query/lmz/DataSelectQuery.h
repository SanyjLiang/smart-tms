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
#ifndef _LMZ_DATA_SELECT_QUERY_DATA_SELECT_QUERY_
#define _LMZ_DATA_SELECT_QUERY_DATA_SELECT_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Query model of the shipper name list, used when creating an order.
 */
class GetShipperNameQuery : public PageQuery
{
	DTO_INIT(GetShipperNameQuery, PageQuery);

	// Enterprise id the shippers belong to
	API_DTO_FIELD_DEFAULT(Int64, enterpriseId, ZH_WORDS_GETTER("data-selection.field.enterpriseId"));
	// Short name keyword, optional
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("data-selection.field.keywords"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_LMZ_DATA_SELECT_QUERY_DATA_SELECT_QUERY_