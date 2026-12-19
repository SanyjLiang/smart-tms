#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/22 16:30:00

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
#ifndef _GET_AREA_CHILDREN_QUERY_
#define _GET_AREA_CHILDREN_QUERY_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * GetAreaChildrenQuery - query params for "get children of a region".
 *
 * parentCode default 0 means "query province level" (parent_code = 0 in t_area).
 * Not extending PageQuery: a region has only a few dozen children at most.
 */
class GetAreaChildrenQuery : public oatpp::DTO
{
	DTO_INIT(GetAreaChildrenQuery, DTO);
	DTO_FIELD(Int32, parentCode) = 0;
	DTO_FIELD_INFO(parentCode) {
		info->description = ZH_WORDS_GETTER("data-selection.field.parentCode");
		info->required = false;
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_AREA_CHILDREN_QUERY_