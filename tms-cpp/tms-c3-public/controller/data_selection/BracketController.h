/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 14:10:00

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
#ifndef _BRACKET_CONTROLLER_
#define _BRACKET_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/data_selection/BracketQuery.h"
#include "domain/dto/data_selection/BracketDTO.h"
#include "domain/vo/data_selection/BracketVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data_selection.tag")

class BracketController : public oatpp::web::server::api::ApiController
{
	// 声明本控制器的访问入口
	API_ACCESS_DECLARE(BracketController);
public: // Endpoint definition
	// 查询挂车名称列表，供下拉使用（条件 + 分页）
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("bracket.query-all.summary"),
		queryTrailerNames,
		BracketNamePageJsonVO::Wrapper,
		API_TAG,
		API_DEF_QUERY_PARAM_BUILD(BracketQuery);
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-trailer", queryTrailerNames, BracketQuery, execQueryNameList(query, authObject->getPayload()));
private: // Endpoint implementation
	// 先校验参数，再交给 service 查询
	BracketNamePageJsonVO::Wrapper execQueryNameList(const BracketQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_BRACKET_CONTROLLER_
