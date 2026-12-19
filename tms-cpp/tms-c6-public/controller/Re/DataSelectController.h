#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/21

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
#ifndef _RE_DATA_SELECT_CONTROLLER_
#define _RE_DATA_SELECT_CONTROLLER_
#include "domain/query/Re/DataSelectQuery.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/Re/dataSelectVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("data-selection.tag")
// Data select API controller
class ReDataSelectController : public oatpp::web::server::api::ApiController
{
	// Define controller access entry
	API_ACCESS_DECLARE(ReDataSelectController);
public: // Define endpoints
	// Query vehicle name list with pagination by vehicle number
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.vehicle.summary"), queryVehicleNames, VehicleNamePageJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(VehicleNameQuery);
		info->description = ZH_WORDS_GETTER("data-selection.description");
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-vehicle", queryVehicleNames, VehicleNameQuery, execQueryVehicleNames(query, authObject->getPayload()));
	// Query employee name list by name
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.employee.summary"), queryEmployeeNames, EmployeeNameListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(EmployeeNameQuery);
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-employee", queryEmployeeNames, EmployeeNameQuery, execQueryEmployeeNames(query, authObject->getPayload()));

private: // Define endpoint execution functions
	// Execute vehicle name list query
	VehicleNamePageJsonVO::Wrapper execQueryVehicleNames(const VehicleNameQuery::Wrapper& query, const PayloadDTO& payload);
	// Execute employee name list query
	EmployeeNameListJsonVO::Wrapper execQueryEmployeeNames(const EmployeeNameQuery::Wrapper& query, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_RE_DATA_SELECT_CONTROLLER_
