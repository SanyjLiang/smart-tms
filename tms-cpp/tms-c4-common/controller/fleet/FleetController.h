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
#ifndef _FLEETCONTROLLER_H_
#define _FLEETCONTROLLER_H_

#include "domain/query/FleetQuery.h"
#include "domain/vo/FleetVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

class FleetController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FleetController);
public:
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("fleet.query-all.summary"),
        queryAllFleet, FleetQuery, FleetPageJsonVO::Wrapper, ZH_WORDS_GETTER("fleet.tag"));

    ENDPOINT(API_M_GET, "/app/common/data-selection/query-fleet", queryAllFleet,
        QUERIES(QueryParams, params), API_HANDLER_AUTH_PARAME)
    {
        API_HANDLER_RESP_VO(execQueryAll(params, authObject->getPayload()));
    }

private:
    FleetPageJsonVO::Wrapper execQueryAll(const QueryParams& params, const PayloadDTO& caller);
};

#include OATPP_CODEGEN_END(ApiController)

#endif
