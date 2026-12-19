#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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
#ifndef _EMPLOYEE_CONTROLLER_H_
#define _EMPLOYEE_CONTROLLER_H_

#include "ApiHelper.h"
#include "ServerInfo.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/employee/EmployeeQuery.h"
#include "domain/vo/employee/EmployeeNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

/**
 * Employee query endpoints for the mobile side.
 */
class EmployeeController : public oatpp::web::server::api::ApiController
{
	// Declare controller access entry
	API_ACCESS_DECLARE(EmployeeController);
public:
	// Endpoint info: query employee name list by condition
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("data-selection.employee.summary"),
		queryEmployeeNameList, EmployeeQuery, EmployeeNameVOListVO::Wrapper, API_TAG);
	// Endpoint binding
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-employee", queryEmployeeNameList,
		EmployeeQuery, execQueryEmployeeNameList(query, authObject->getPayload().getEnterpriseId()));
private:
	// Execute employee name list query, implemented in the cpp file
	EmployeeNameVOListVO::Wrapper execQueryEmployeeNameList(const EmployeeQuery::Wrapper& query, int64_t enterpriseId);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_EMPLOYEE_CONTROLLER_H_
