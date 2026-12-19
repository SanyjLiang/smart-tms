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
#include "domain/query/selection/BracketListQuery.h"
#include "domain/vo/selection/BracketListVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("selection.tag")
class BracketListController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(BracketListController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("selection.bracket"), queryBracketList,
        BracketPageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(BracketQuery);
        info->queryParams["pageIndex"].description = ZH_WORDS_GETTER("selection.page-index");
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].description = ZH_WORDS_GETTER("selection.page-size");
        info->queryParams["pageSize"].required = false;
        info->responses.at(Status::CODE_200).addExample("success", createExample(BracketQuery::createShared()));
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/data-selection/query-trailer", queryBracketList,
        QUERIES(QueryParams, queryParams),
        validateQueryParams(queryParams);
        API_HANDLER_QUERY_PARAM(query, BracketQuery, queryParams);
        OATPP_ASSERT_HTTP(authObject && authObject->getPayload().getEnterpriseId() > 0,
            Status::CODE_403, "Invalid enterprise scope");
        try {
            API_HANDLER_RESP_VO(execQueryList(query, authObject->getPayload().getEnterpriseId()));
        } catch (const std::exception& e) {
            std::cerr << "Selection query failed: " << e.what() << std::endl;
            return handleError(Status::CODE_500, "Selection query failed");
        }
    );
private:
    static void validateQueryParams(const QueryParams& params);
    static BracketPageJsonVO::Wrapper createExample(const BracketQuery::Wrapper& query);
    static BracketPageJsonVO::Wrapper execQueryList(const BracketQuery::Wrapper& query, int64_t enterpriseId);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
