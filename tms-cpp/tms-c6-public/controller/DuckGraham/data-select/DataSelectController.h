#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/21 13:30:00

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
#ifndef _DATA_SELECT_CONTROLLER_
#define _DATA_SELECT_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/DuckGraham/data-select/InTransitCostItemListVO.h"
#include "domain/query/DuckGraham/data-select/DataSelectQuery.h"


#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

/**
 * Data selection controller
 */
class DataSelectController: public oatpp::web::server::api::ApiController
{

    API_ACCESS_DECLARE(DataSelectController);

public:
    // Define endpoint information with query parameters for Swagger docs
    ENDPOINT_INFO(queryInTransitCostItemList) {
        API_DEF_ADD_TITLE(ZH_WORDS_GETTER("data-selection.car-cost-category.summary"));
        API_DEF_ADD_AUTH();
        API_DEF_ADD_RSP_JSON_WRAPPER(InTransitCostItemListVO);
        API_DEF_ADD_TAG(API_TAG);
        info->description = ZH_WORDS_GETTER("data-selection.description");
        API_DEF_QUERY_PARAM_BUILD(DataSelectQuery);
        info->queryParams["keywords"].required = false;
        info->queryParams["costType"].required = false;
        info->queryParams["payMode"].required = false;
    }

    // Define endpoint handler to parse query and call execute method
    ENDPOINT(API_M_GET, "/app/common/data-selection/query-car-cost-category", queryInTransitCostItemList, QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
        // Parse query params into Query domain model
        API_HANDLER_QUERY_PARAM(query, DataSelectQuery, queryParams);
        // Call execute function
        API_HANDLER_RESP_VO(execQueryInTransitCostItemList(query));
    }

private:
    // Execute query in-transit cost item list
    InTransitCostItemListVO::Wrapper execQueryInTransitCostItemList(const DataSelectQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DATA_SELECT_CONTROLLER_