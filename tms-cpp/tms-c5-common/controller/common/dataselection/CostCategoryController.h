#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
#ifndef _COST_CATEGORY_CONTROLLER_
#define _COST_CATEGORY_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/CostCategoryQuery.h"
#include "domain/dto/common/dataselection/CostCategoryDTO.h"
#include "domain/vo/common/dataselection/CostCategoryVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("cost_category.tags.t1")

// Swagger response example and the success test payload share this builder.
CostCategoryJsonVO::Wrapper createCostCategoryTestData();

class CostCategoryController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CostCategoryController);
public:
    // Query cost category list. The costType example is documentation only.
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("cost_category.query-all.summary"),
        queryCostCategory,
        CostCategoryJsonVO::Wrapper,
        API_TAG,
        API_DEF_QUERY_PARAM_BUILD(CostCategoryQuery);
        info->queryParams["costType"].addExample("default", oatpp::Int32(10));
        info->responses[Status::CODE_200].addExample("success", createCostCategoryTestData());
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-car-cost-category", queryCostCategory, CostCategoryQuery, execQueryCostCategory(query, authObject->getPayload()));

private:
    CostCategoryJsonVO::Wrapper execQueryCostCategory(const CostCategoryQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_COST_CATEGORY_CONTROLLER_
