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
#include "stdafx.h"
#include "NoticeController.h"
#include "service/notice/NoticeService.h"
#include <charconv>
#include <exception>
#include <optional>

namespace {

constexpr v_int32 EMPLOYEE_USER_TYPE = 1;
constexpr v_int32 DRIVER_USER_TYPE = 2;
constexpr v_uint64 DRIVER_EXAMPLE_NOTICE_ID = 1002ULL;

std::optional<std::int64_t> getNoticeReaderId(const PayloadDTO& payload)
{
    if (payload.getEnterpriseId() <= 0)
    {
        return std::nullopt;
    }
    if (payload.getUserType() == DRIVER_USER_TYPE)
    {
        return 0;
    }

    const auto id = payload.getId();
    std::int64_t employeeId = 0;
    const auto end = id.data() + id.size();
    const auto result = std::from_chars(id.data(), end, employeeId);
    if (result.ec != std::errc{} || result.ptr != end || employeeId <= 0)
    {
        return std::nullopt;
    }
    return employeeId;
}

// 构建 Swagger 文档使用的示例数据。
void fillNoticeExample(NoticeListItemDTO& notice, v_uint64 noticeId)
{
    notice.noticeId = noticeId;
    notice.title = ZH_WORDS_GETTER(noticeId == DRIVER_EXAMPLE_NOTICE_ID
        ? "notice.example.driver-title" : "notice.example.title");
    notice.noticeTypeId = 1ULL;
    notice.publishTime = "2026-03-28T09:30:00+08:00";
    notice.author = ZH_WORDS_GETTER("notice.example.author");
}

} // 匿名命名空间

v_int32 NoticeController::getNoticePushType(const PayloadDTO& payload)
{
    switch (payload.getUserType())
    {
    case EMPLOYEE_USER_TYPE:
        return NoticeListQuery::PLATFORM_PUSH_TYPE;
    case DRIVER_USER_TYPE:
        return NoticeListQuery::DRIVER_PUSH_TYPE;
    default:
        return 0;
    }
}

NoticeListJsonVO::Wrapper NoticeController::createNoticeListExample(v_int32 pushType)
{
    const auto noticeId = pushType == NoticeListQuery::DRIVER_PUSH_TYPE
        ? DRIVER_EXAMPLE_NOTICE_ID : static_cast<v_uint64>(EXAMPLE_NOTICE_ID);
    auto notice = NoticeListItemDTO::createShared();
    fillNoticeExample(*notice.get(), noticeId);
    auto page = NoticePageDTO::createShared();
    auto notices = oatpp::List<NoticeListItemDTO::Wrapper>::createShared();
    notices->push_back(notice);
    page->initAll(1, 10, 1, 1, notices);

    auto result = NoticeListJsonVO::createShared();
    result->success(page);
    return result;
}

NoticeDetailJsonVO::Wrapper NoticeController::createNoticeDetailExample()
{
    auto notice = NoticeDetailDTO::createShared();
    fillNoticeExample(*notice.get(), static_cast<v_uint64>(EXAMPLE_NOTICE_ID));
    // 详情在列表公共字段的基础上补充纯文本正文与附件。
    notice->contentText = ZH_WORDS_GETTER("notice.example.content-introduction") + "\n" +
        ZH_WORDS_GETTER("notice.example.content-first-item");
    notice->attachment = "";

    auto result = NoticeDetailJsonVO::createShared();
    result->success(notice);
    return result;
}

std::shared_ptr<NoticeController::OutgoingResponse> NoticeController::execQueryAllNotices(
    const NoticeListQuery& query, const PayloadDTO& payload)
{
    const auto employeeId = getNoticeReaderId(payload);
    if (!employeeId)
    {
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("notice.error.identity"));
    }
    try
    {
        auto result = NoticeListJsonVO::createShared();
        result->success(NoticeService().queryAllNotices(
            payload.getEnterpriseId(), query, *employeeId));
        API_HANDLER_RESP_VO(result);
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("NoticeController", "%s", error.what());
        return handleError(Status::CODE_500, ZH_WORDS_GETTER("notice.error.query-failed"));
    }
}

std::shared_ptr<NoticeController::OutgoingResponse> NoticeController::execQueryNoticeDetail(
    const NoticeDetailQuery& query, const PayloadDTO& payload)
{
    const auto employeeId = getNoticeReaderId(payload);
    if (!employeeId)
    {
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("notice.error.identity"));
    }
    try
    {
        const auto notice = NoticeService().queryNoticeDetail(
            payload.getEnterpriseId(), getNoticePushType(payload), *employeeId, query.noticeId.getValue(0));
        if (!notice)
        {
            return handleError(Status::CODE_404, ZH_WORDS_GETTER("notice.error.not-found"));
        }
        auto result = NoticeDetailJsonVO::createShared();
        result->success(notice);
        API_HANDLER_RESP_VO(result);
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("NoticeController", "%s", error.what());
        return handleError(Status::CODE_500, ZH_WORDS_GETTER("notice.error.query-failed"));
    }
}
