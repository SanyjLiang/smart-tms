#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:49:34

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
#ifndef _NOTICECONTROLLER_H_
#define _NOTICECONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/notice_announcement/noticeQuery.h"
#include "domain/vo/notice_announcement/noticeVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("notice.tag")

class noticeController : public oatpp::web::server::api::ApiController
{
	// Define the controller access entry
	API_ACCESS_DECLARE(noticeController);
public: // Define endpoints
	// Query notice detail
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("notice.query-one.summary"), queryOneNotice, noticeQuery, noticeJsonVO::Wrapper, API_TAG);
	ENDPOINT(API_M_GET, "/app/common/notice/query-one", queryOneNotice,
		QUERIES(QueryParams, queryParams),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request)) 
	{
		API_HANDLER_QUERY_PARAM(query, noticeQuery, queryParams);
		API_HANDLER_RESP_VO(executeQueryOne(query, authObject->getPayload(), request));
	}

	// Query notice list (conditions + paging)
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("notice.query-all.summary"), queryAllNotice, noticePageQuery, noticePageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/notice/query-all", queryAllNotice, noticePageQuery, executeQueryAll(query,authObject->getPayload()));

private: // Define endpoint execution functions
	// Query all notices
	noticePageJsonVO::Wrapper executeQueryAll(const noticePageQuery::Wrapper& query,const PayloadDTO&payload);
	// Query notice detail
	noticeJsonVO::Wrapper executeQueryOne(const noticeQuery::Wrapper& query, const PayloadDTO& payload,const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_NOTICECONTROLLER_H_
