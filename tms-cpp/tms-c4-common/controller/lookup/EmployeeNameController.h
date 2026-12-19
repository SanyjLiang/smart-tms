#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#ifndef C4_COMMON_EMPLOYEE_NAME_CONTROLLER_H
#define C4_COMMON_EMPLOYEE_NAME_CONTROLLER_H

#include "domain/query/lookup/EmployeeNameQuery.h"
#include "domain/vo/lookup/EmployeeNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("employee.tags.t1")

class EmployeeNameController : public oatpp::web::server::api::ApiController {
    API_ACCESS_DECLARE(EmployeeNameController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("employee.list.summary"), listEmployeeNames, EmployeeNameVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(EmployeeNameQuery);
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json"););
    ENDPOINT(API_M_GET, "/app/common/data-selection/query-employee", listEmployeeNames, API_HANDLER_AUTH_PARAME, QUERIES(QueryParams, params)) {
        return execListNames(params, authObject->getPayload());
    }
private:
    std::shared_ptr<OutgoingResponse> execListNames(const QueryParams& params, const PayloadDTO& user);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // C4_COMMON_EMPLOYEE_NAME_CONTROLLER_H
