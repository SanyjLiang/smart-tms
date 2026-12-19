#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/20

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

#include "domain/query/notice/NoticeQuery.h"
#include "domain/vo/notice/NoticeVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class NoticeController : public oatpp::web::server::api::ApiController
{
    // 定义控制器访问入口，使用项目统一的令牌认证。
    API_ACCESS_DECLARE(NoticeController);

public:
    // 定义公告列表分页及筛选查询参数，并展示两端的 Swagger 示例。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("notice.query-all.summary"), queryAllNotices,
        NoticeListJsonVO::Wrapper, ZH_WORDS_GETTER("notice.tag"),
        info->description = ZH_WORDS_GETTER("notice.query-all.description");
        namespace web = oatpp::web;
        API_DEF_QUERY_PARAM_BUILD(NoticeListQuery);
        auto& noticePushType = info->queryParams["noticePushType"];
        noticePushType.description = ZH_WORDS_GETTER("notice.field.notice-push-type");
        noticePushType.addExample("platform", Int32(NoticeListQuery::PLATFORM_PUSH_TYPE));
        noticePushType.addExample("driver", Int32(NoticeListQuery::DRIVER_PUSH_TYPE));

        auto& response = info->responses.at(Status::CODE_200);
        response.addExample("platform", createNoticeListExample(NoticeListQuery::PLATFORM_PUSH_TYPE));
        response.addExample("driver", createNoticeListExample(NoticeListQuery::DRIVER_PUSH_TYPE));
    );

    // 绑定公告列表路由，使用项目封装保留自定义的 400 和 403 响应。
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/notice/query-all", queryAllNotices, QUERIES(QueryParams, queryParams),
        API_HANDLER_QUERY_PARAM(query, NoticeListQuery, queryParams);
        if (const auto error = query->validate())
        {
            return handleError(Status::CODE_400, error);
        }
        // 端类型必须与登录凭证中的用户类型对应。
        if (query->noticePushType != getNoticePushType(authObject->getPayload()))
        {
            return handleError(Status::CODE_403, ZH_WORDS_GETTER("notice.error.notice-push-type-forbidden"));
        }

        return execQueryAllNotices(*query.get(), authObject->getPayload());
    );

    // 定义公告详情接口的说明、必填编号和成功响应示例。
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("notice.query-one.summary"), queryNoticeDetail,
        NoticeDetailJsonVO::Wrapper, ZH_WORDS_GETTER("notice.tag"),
        info->description = ZH_WORDS_GETTER("notice.query-one.description");
        auto& noticeId = info->queryParams.add<Int64>("noticeId");
        noticeId.description = ZH_WORDS_GETTER("notice.field.notice-id");
        // 此编号仅用于 Swagger 示例。请求必须提供实际要查询的编号。
        noticeId.addExample("example", Int64(EXAMPLE_NOTICE_ID));
        info->responses.at(Status::CODE_200).addExample("success", createNoticeDetailExample());
    );

    // 绑定公告详情路由，按请求中的编号组装查询对象。
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/notice/query-one", queryNoticeDetail,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        auto query = NoticeDetailQuery::createShared();
        query->parseNoticeId(request->getQueryParameter("noticeId"));
        if (const auto error = query->validate())
        {
            return handleError(Status::CODE_400, error);
        }
        if (getNoticePushType(authObject->getPayload()) == 0)
        {
            return handleError(Status::CODE_403, ZH_WORDS_GETTER("notice.error.user-type"));
        }
        return execQueryNoticeDetail(*query.get(), authObject->getPayload());
    );

private:
    // 列表样例与详情样例使用同一个公告编号，便于联调跳转。
    static constexpr v_int64 EXAMPLE_NOTICE_ID = 1001;

    // 根据登录凭证识别公告端类型，其他用户类型返回 0。
    static v_int32 getNoticePushType(const PayloadDTO& payload);

    static NoticeListJsonVO::Wrapper createNoticeListExample(v_int32 pushType);
    static NoticeDetailJsonVO::Wrapper createNoticeDetailExample();

    std::shared_ptr<OutgoingResponse> execQueryAllNotices(const NoticeListQuery& query, const PayloadDTO& payload);
    std::shared_ptr<OutgoingResponse> execQueryNoticeDetail(const NoticeDetailQuery& query, const PayloadDTO& payload);
};

#include OATPP_CODEGEN_END(ApiController)
