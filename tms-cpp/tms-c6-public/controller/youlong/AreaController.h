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
#ifndef _AREA_CONTROLLER_
#define _AREA_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/youlong/GetAreaChildrenQuery.h"
#include "domain/vo/youlong/GetAreaChildrenVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

/**
 * Area interface (children list)
 */
class AreaController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(AreaController);
public:
	// * list: GET /area/query-children?parentCode=110000
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("data-selection.area.summary"), queryAreaChildren, GetAreaChildrenJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "parentCode", ZH_WORDS_GETTER("data-selection.field.parentCode"), "0", false);
		info->description = ZH_WORDS_GETTER("data-selection.description");
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_GET, "/app/common/data-selection/query-area", queryAreaChildren, QUERY(String, parentCode),
		execQueryAreaChildren(parentCode));

private:
	// * empty body for now, fill in module 04
	GetAreaChildrenJsonVO::Wrapper execQueryAreaChildren(const String& parentCode);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_AREA_CONTROLLER_