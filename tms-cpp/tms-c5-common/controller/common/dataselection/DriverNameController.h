#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: T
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
#ifndef _DRIVER_NAME_CONTROLLER_
#define _DRIVER_NAME_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/DriverNameQuery.h"
#include "domain/dto/common/dataselection/DriverNameDTO.h"
#include "domain/vo/common/dataselection/DriverNameVO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("common.tags.t1")
/**
 * Controller of the driver name list interface (condition + paging).
 * It feeds the driver picker of the platform pages and the driver name
 * filter of the mobile pages.
 */
class DriverNameController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DriverNameController);
public:
	// Get the driver name list
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("common.driver-name.summary"), listDriverNames, DriverNameQuery, DriverNamePageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-driver", listDriverNames, DriverNameQuery, execDriverNames(query, authObject->getPayload()));
private:
	DriverNamePageJsonVO::Wrapper execDriverNames(const DriverNameQuery::Wrapper& query, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_DRIVER_NAME_CONTROLLER_
