/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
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
#include "stdafx.h"
#include "NoticeService.h"
#include "dao/D1LiNk/NoticeDAO.h"
#include "domain/dto/PayloadDTO.h"
#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace
{
constexpr int32_t EMPLOYEE_USER_TYPE = 1;
constexpr int32_t DRIVER_USER_TYPE = 2;

// Numeric id of the token payload, a non numeric id is rejected as an invalid parameter.
uint64_t parseId(std::string_view text)
{
    uint64_t id = 0;
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, id);
    if (result.ec != std::errc{} || result.ptr != end || id == 0)
    {
        throw std::invalid_argument("Expected a positive numeric ID");
    }
    return id;
}

// t_notice stores bigint ids as strings in the DO, convert them for the DTO.
std::uint64_t toUInt64(const std::string& value)
{
    if (value.empty())
    {
        return 0;
    }
    try
    {
        return static_cast<std::uint64_t>(std::stoull(value));
    }
    catch (const std::exception&)
    {
        return 0;
    }
}
}

NoticeDetailDTO::Wrapper D1NoticeService::getDetail(const NoticeDetailQuery::Wrapper& query,
                                                   const PayloadDTO& payload,
                                                   const std::string& ip,
                                                   const std::string& userAgent) const
{
    const uint64_t noticeId = query && query->noticeId ? query->noticeId.getValue(0) : 0;
    if (noticeId == 0)
    {
        throw std::invalid_argument("noticeId is required");
    }

    const auto userId = parseId(payload.getId());
    const auto audience = payload.getUserType() == DRIVER_USER_TYPE ? NoticeAudience::Driver : NoticeAudience::Platform;
    auto notice = D1NoticeDAO().queryAndRecordView(noticeId, payload.getEnterpriseId(), audience, userId, ip, userAgent);
    if (!notice)
    {
        return {};
    }

    auto data = NoticeDetailDTO::createShared();
    data->noticeId = toUInt64(notice->getNoticeId());
    data->title = notice->getTitle();
    data->noticeTypeId = toUInt64(notice->getNoticeTypeId());
    data->publishTime = notice->getPublishTime();
    data->contentText = notice->getContentText();
    const auto author = notice->getAuthorPtr();
    const auto attachment = notice->getAttachmentPtr();
    data->author = author ? oatpp::String(*author) : nullptr;
    data->attachment = attachment ? oatpp::String(*attachment) : nullptr;
    return data;
}
