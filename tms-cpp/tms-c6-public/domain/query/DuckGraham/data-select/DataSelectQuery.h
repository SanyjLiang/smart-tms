#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:36:29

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
#ifndef _DATESELECT_QUERY_
#define _DATESELECT_QUERY_

#include "../../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * In-transit cost category query object.
 */
class DataSelectQuery : public oatpp::DTO
{
	DTO_INIT(DataSelectQuery, DTO);

    // Category name keyword, matched by containment
	API_DTO_FIELD_DEFAULT(String, keywords, ZH_WORDS_GETTER("data-selection.field.keywords"));
    // Cost type, 0 or absent means no filter
	API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("data-selection.field.costType"));
    // Pay mode, 0 or absent means no filter
	API_DTO_FIELD_DEFAULT(Int32, payMode, ZH_WORDS_GETTER("data-selection.field.payMode"));
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DATESELECT_QUERY_