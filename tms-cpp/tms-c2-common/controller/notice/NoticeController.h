#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 18:00:00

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

#ifndef _NOTICE_CONTROLLER_
#define _NOTICE_CONTROLLER_

#include "domain/query/notice/NoticeQuery.h"
#include "domain/vo/notice/NoticeVO.h"
#include "ApiHelper.h"
#include "ServerInfo.h"

#include <string>

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("notice.tag")

class NoticeController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(NoticeController);
public:
	// Define the query-all notice interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.query-all.summary"), queryAllNotices,
        NoticePageJsonVO::Wrapper, API_TAG,
        namespace web = oatpp::web;
        API_DEF_QUERY_PARAM_BUILD(NoticeQuery);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/notice/query-all", queryAllNotices,
        NoticeQuery, execQueryAllNotices(query, authObject));

	// Define the query-one notice interface
    ENDPOINT_INFO(queryOneNotice)
    {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("notice.query-one.summary"),
            NoticeDetailJsonVO::Wrapper, API_TAG);
        auto& noticeId = info->queryParams["noticeId"];
        noticeId.description = ZH_WORDS_GETTER("notice.field.noticeId");
        noticeId.addExample("default", UInt64(10086));
        noticeId.required = true;
    }
    ENDPOINT(API_M_GET, "/app/common/notice/query-one", queryOneNotice,
        QUERY(UInt64, noticeId),
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        API_HANDLER_AUTH_PARAME)
    {
        API_HANDLER_RESP_VO(execQueryOneNotice(noticeId, request, authObject));
    }

private:
    NoticePageJsonVO::Wrapper execQueryAllNotices(const NoticeQuery::Wrapper& query,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
    NoticeDetailJsonVO::Wrapper execQueryOneNotice(const UInt64& noticeId,
        const std::shared_ptr<IncomingRequest>& request,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_NOTICE_CONTROLLER_
