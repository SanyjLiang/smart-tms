/*
 Copyright Zero One Star. All rights reserved.
 @Author: Fengyue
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
#ifndef _EMPLOYEE_DATA_CONTROLLER_H_
#define _EMPLOYEE_DATA_CONTROLLER_H_
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/EmployeeNameQuery.h"
#include "domain/vo/common/dataselection/EmployeeNameVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("employee.tag")
class EmployeeDataController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(EmployeeDataController);
public:
	// Query the employee name list with conditions and paging
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("employee.query-all.summary"),
		queryAllEmployeeName, EmployeeNameQuery, EmployeeNamePageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-employee",
		queryAllEmployeeName, EmployeeNameQuery, executeQueryAll(query, authObject->getPayload()));
private:
	EmployeeNamePageJsonVO::Wrapper executeQueryAll(const EmployeeNameQuery::Wrapper& query, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_EMPLOYEE_DATA_CONTROLLER_H_
