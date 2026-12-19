#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: Qiling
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
#ifndef _NOTICE_EMPLOYEE_CONTROLLER_H_
#define _NOTICE_EMPLOYEE_CONTROLLER_H_
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/common/notice/NoticeEmployeeQuery.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/common/notice/NoticePageVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("notice.tag")
class NoticeEmployeeController : public oatpp::web::server::api::ApiController
{
	// Construct endpoint object and authorization handler
	API_ACCESS_DECLARE(NoticeEmployeeController);
public: // Endpoints
	// Query notice list for the current employee
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("notice.query-all.summary"), queryEmployeeNotice, NoticeEmployeeQuery, NoticePageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/notice/query-all", queryEmployeeNotice, NoticeEmployeeQuery, executeQueryEmployee(query, authObject->getPayload()));
private: // Endpoint executors
	// Execute notice list query
	NoticePageJsonVO::Wrapper executeQueryEmployee(const NoticeEmployeeQuery::Wrapper& query, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_NOTICE_EMPLOYEE_CONTROLLER_H_
