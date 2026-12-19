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
#ifndef _AREA_CHILDREN_CONTROLLER_
#define _AREA_CHILDREN_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/AreaChildrenQuery.h"
#include "domain/vo/common/dataselection/AreaChildrenVO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("common.tags.t1")
/**
 * Controller of the child area list interface.
 *
 * It feeds the region picker of the mobile pages: the picker asks the
 * provinces with parentCode = 0, then the cities of the selected
 * province, then the districts of the selected city.
 */
class AreaChildrenController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(AreaChildrenController);
public:
	// Get the child areas of one parent area
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("common.area-child.summary"), listAreaChildren, AreaChildrenQuery, AreaChildrenJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-area", listAreaChildren, AreaChildrenQuery, execAreaChildren(query, authObject->getPayload()));
private:
	AreaChildrenJsonVO::Wrapper execAreaChildren(const AreaChildrenQuery::Wrapper& query, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_AREA_CHILDREN_CONTROLLER_
