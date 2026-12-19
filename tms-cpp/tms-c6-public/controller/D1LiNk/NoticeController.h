#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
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
#ifndef TMS_C6_NOTICE_CONTROLLER_H
#define TMS_C6_NOTICE_CONTROLLER_H

#include "domain/query/D1LiNk/NoticeDetailQuery.h"
#include "domain/vo/D1LiNk/NoticeDetailVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("notice.tag")

class D1NoticeController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(D1NoticeController);

public:
    // noticeId is numeric, same contract as the C8 deployment
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.query-one.summary"), queryNoticeDetail, NoticeDetailVO::Wrapper, API_TAG,
        API_DEF_ADD_QUERY_PARAMS(UInt64, "noticeId", ZH_WORDS_GETTER("notice.field.noticeId"), 10086, true);
    );
    ENDPOINT(API_M_GET, "/app/common/notice/query-one", queryNoticeDetail,
             QUERIES(QueryParams, queryParams),
             REQUEST(std::shared_ptr<oatpp::web::protocol::http::incoming::Request>, request),
             API_HANDLER_AUTH_PARAME)
    {
        auto query = NoticeDetailQuery::createShared();
        const auto rawId = queryParams.get("noticeId");
        if (rawId)
        {
            try
            {
                query->noticeId = static_cast<v_uint64>(std::stoull(rawId->c_str()));
            }
            catch (const std::exception&)
            {
                // A non numeric id is reported as an invalid parameter below
                query->noticeId = v_uint64(0);
            }
        }
        API_HANDLER_RESP_VO(execQueryNoticeDetail(query, request, authObject));
    }

private:
    NoticeDetailVO::Wrapper execQueryNoticeDetail(const NoticeDetailQuery::Wrapper& query,
        const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // TMS_C6_NOTICE_CONTROLLER_H
