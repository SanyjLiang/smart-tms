#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/26 10:00:00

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
#ifndef _DRIVERCOST_CONTROLLER_
#define _DRIVERCOST_CONTROLLER_

#include "domain/query/driver-cost/DriverCostQuery.h"
#include "domain/dto/driver-cost/DriverCostDTO.h"
#include "domain/vo/driver-cost/DriverCostVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver-cost.tag")

// Unified driver cost controller for the cost list and cost detail pages.
class DriverCostController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(DriverCostController);
public:
    // Interface 1: unified cost list with filters and pagination
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("driver-cost.query-page.summary"),
        queryDriverCostPage, DriverCostQuery, DriverCostPageJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/driver-cost/page", queryDriverCostPage,
        DriverCostQuery, execQueryDriverCostPage(query));

    // Interface 2: unified cost detail by cost id
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("driver-cost.query-one.summary"), queryDriverCostDetail,
        DriverCostJsonVO::Wrapper, API_TAG,
        auto& costIdParam = info->pathParams.add<String>("costId");
        costIdParam.description = ZH_WORDS_GETTER("driver-cost.field.costId");
        costIdParam.required = true;
        info->responses.at(Status::CODE_200).addExample("success", exampleDetail());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/driver-cost/{costId}", queryDriverCostDetail,
        PATH(String, costId, "costId"), execQueryDriverCostDetail(costId));

private:
    // Query one page of unified cost records
    DriverCostPageJsonVO::Wrapper execQueryDriverCostPage(const DriverCostQuery::Wrapper& query);
    // Query one unified cost detail
    DriverCostJsonVO::Wrapper execQueryDriverCostDetail(const String& costId);

    // Swagger response examples
    static DriverCostPageJsonVO::Wrapper examplePage();
    static DriverCostJsonVO::Wrapper exampleDetail();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)
#endif // !_DRIVERCOST_CONTROLLER_
