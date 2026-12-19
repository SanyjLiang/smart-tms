#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: Tanglong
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
#ifndef _FLEET_NAME_CONTROLLER_
#define _FLEET_NAME_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/FleetNameQuery.h"
#include "domain/dto/common/dataselection/FleetNameDTO.h"
#include "domain/vo/common/dataselection/FleetNameVO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("common.tags.t1")
/**
 * Controller of the fleet name list interface (condition + paging).
 */
class FleetNameController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(FleetNameController);
public:
	// Get the fleet name list
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("common.fleet-name.summary"), listFleetNames, FleetNameQuery, FleetNamePageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-fleet", listFleetNames, FleetNameQuery, execFleetNames(query, authObject->getPayload()));
private:
	FleetNamePageJsonVO::Wrapper execFleetNames(const FleetNameQuery::Wrapper& query, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_FLEET_NAME_CONTROLLER_
