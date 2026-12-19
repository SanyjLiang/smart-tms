#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 23:16:00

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

#include "domain/query/selection/AreaChildrenQuery.h"
#include "domain/vo/selection/AreaNameListVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("selection.tag")

/**
 * Controller for child region name selection.
 */
class AreaController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(AreaController);

public:
	// Endpoint metadata for child region query
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("selection.area"), queryChildren,
		AreaNameListVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(AreaChildrenQuery);
		info->queryParams["parentCode"].required = false;
		info->queryParams["parentCode"].addExample("beijingCity", oatpp::String("110100"));
		info->queryParams["areaName"].required = false;
		info->queryParams["areaName"].addExample("fuzzy", oatpp::String(ZH_WORDS_GETTER("area.example.fuzzy-keyword")));

		auto& resp = info->responses.at(Status::CODE_200);
		resp.addExample("top-level", makeTopLevelExample());
		resp.addExample("fuzzy-search", makeFuzzyExample());
		resp.addExample("params-invalid", makeErrorResponse(ZH_WORDS_GETTER("selection.error.area-parent-code")));
	);

	// 绑定子级地区查询路由
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET, "/app/common/data-selection/query-area", queryChildren,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_RESP_VO(handleQueryChildren(queryParams));
	);

private:
	static AreaNameListVO::Wrapper makeTopLevelExample();
	static AreaNameListVO::Wrapper makeFuzzyExample();
	static AreaNameListVO::Wrapper makeErrorResponse(
		const std::string& message, int code = RS_PARAMS_INVALID.getCode());
	static AreaNameListVO::Wrapper handleQueryChildren(const QueryParams& queryParams);
	static AreaNameListVO::Wrapper execQueryChildren(const AreaChildrenQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_AREA_CONTROLLER_
