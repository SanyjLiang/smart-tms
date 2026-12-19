#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18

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
#ifndef _REGION_CONTROLLER_H_
#define _REGION_CONTROLLER_H_

#include "ApiHelper.h"
#include "domain/query/region/RegionQuery.h"
#include "domain/vo/region/RegionNameVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("region.tag")

class RegionController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(RegionController);

public:
    API_DEF_ENDPOINT_INFO_QUERY(
        ZH_WORDS_GETTER("region.query.summary"),
        queryChildRegionNames,
        RegionQuery,
        RegionNameListJsonVO::Wrapper,
        API_TAG
    );

    API_HANDLER_ENDPOINT_QUERY(
        API_M_GET,
        "/app/common/data-selection/query-area",
        queryChildRegionNames,
        RegionQuery,
        execQueryChildRegionNames(query)
    );

private:
    RegionNameListJsonVO::Wrapper execQueryChildRegionNames(
        const RegionQuery::Wrapper& query
    );
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_REGION_CONTROLLER_H_