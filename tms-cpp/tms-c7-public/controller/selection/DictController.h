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
#ifndef _DICT_CONTROLLER_
#define _DICT_CONTROLLER_

#include "domain/query/selection/DictOptionsQuery.h"
#include "domain/vo/selection/DictOptionListVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("selection.tag")

/**
 * Controller for dictionary option selection.
 */
class DictController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DictController);

public:
	// Endpoint metadata for dictionary option list
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("selection.dict"), queryOptions,
		DictOptionListVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(DictOptionsQuery);
		info->queryParams["dictKeyCode"].required = true;
		info->queryParams["dictKeyCode"].addExample("vehicleType", oatpp::String(DictOptionsQuery::DEFAULT_KEY_CODE));
		info->queryParams["keyword"].required = false;

		auto& resp = info->responses.at(Status::CODE_200);
		resp.addExample("success", makeSuccessExample());
		resp.addExample("params-invalid", makeErrorResponse(ZH_WORDS_GETTER("selection.error.dict-key-code")));
	);

	// 绑定字典名称列表查询路由
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET, "/app/common/data-selection/query-dict-name", queryOptions,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_RESP_VO(handleQueryOptions(queryParams));
	);

private:
	static DictOptionListVO::Wrapper makeSuccessExample();
	static DictOptionListVO::Wrapper makeErrorResponse(
		const std::string& message, int code = RS_PARAMS_INVALID.getCode());
	static DictOptionListVO::Wrapper handleQueryOptions(const QueryParams& queryParams);
	static DictOptionListVO::Wrapper execQueryOptions(const DictOptionsQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_DICT_CONTROLLER_
