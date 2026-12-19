#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "ApiHelper.h"
#include "Macros.h"
#include "ServerInfo.h"
#include "domain/dto/PayloadDTO.h"
#include "../../domain/query/fleet/FleetQuery.h"
#include "domain/vo/fleet/FleetVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("fleet.tag")

class FleetController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FleetController);
public:
    // Endpoint info definition
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("fleet.query-names.summary"),
        queryFleetNames, FleetQuery, FleetPageJsonVO::Wrapper, API_TAG);
    // Endpoint binding
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-fleet", queryFleetNames,
        FleetQuery, execQueryFleetNames(query, authObject->getPayload()));
private:
    FleetPageJsonVO::Wrapper execQueryFleetNames(const FleetQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
