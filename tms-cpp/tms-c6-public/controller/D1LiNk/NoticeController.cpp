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
#include "stdafx.h"
#include "NoticeController.h"
#include "Message.h"
#include "service/D1LiNk/NoticeService.h"
#include "oatpp/web/protocol/http/incoming/Request.hpp"
#include <stdexcept>
#include <string>

namespace
{
    // Return the first non-empty entry of a comma separated header value.
    std::string firstToken(const oatpp::String& value)
    {
        if (!value || value->empty())
        {
            return {};
        }
        std::string text = value.getValue("");
        const auto comma = text.find(',');
        if (comma != std::string::npos)
        {
            text.erase(comma);
        }
        const auto first = text.find_first_not_of(" \t");
        const auto last = text.find_last_not_of(" \t");
        return first == std::string::npos ? std::string() : text.substr(first, last - first + 1);
    }

    // Resolve the client IP from the gateway forwarded headers.
    std::string resolveClientIp(const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
    {
        if (!request)
        {
            return "unknown";
        }
        if (auto ip = firstToken(request->getHeader("X-Forwarded-For")); !ip.empty())
        {
            return ip;
        }
        if (auto ip = firstToken(request->getHeader("X-Real-IP")); !ip.empty())
        {
            return ip;
        }
        if (auto ip = firstToken(request->getHeader("Proxy-Client-IP")); !ip.empty())
        {
            return ip;
        }
        return "unknown";
    }

    // Resolve the raw User-Agent header.
    std::string resolveUserAgent(const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
    {
        if (!request)
        {
            return {};
        }
        const auto value = request->getHeader("User-Agent");
        return value ? value.getValue("") : std::string();
    }
}

/*
 * Error grading follows the C8 deployment of the same endpoint so that the two
 * instances of the tms-c8-common cluster answer identically.
 */
NoticeDetailVO::Wrapper D1NoticeController::execQueryNoticeDetail(const NoticeDetailQuery::Wrapper& query,
                                                                  const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
                                                                  const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    auto response = NoticeDetailVO::createShared();
    if (!authObject)
    {
        response->init(nullptr, RS_UNAUTHORIZED);
        return response;
    }
    const std::uint64_t noticeId = (query && query->noticeId) ? static_cast<std::uint64_t>(query->noticeId.getValue(0)) : 0;
    if (noticeId == 0)
    {
        response->init(nullptr, RS_PARAMS_INVALID);
        return response;
    }

    const auto& payload = authObject->getPayload();
    const auto userType = payload.getUserType();
    if (payload.getEnterpriseId() == 0 || (userType != 1 && userType != 2))
    {
        response->init(nullptr, RS_FORBIDDEN);
        return response;
    }

    try
    {
        auto detail = D1NoticeService().getDetail(query, payload, resolveClientIp(request), resolveUserAgent(request));
        if (!detail)
        {
            response->init(nullptr, RS_FAIL);
            response->message = "Notice is unavailable";
            return response;
        }
        response->success(detail);
    }
    catch (const std::invalid_argument&)
    {
        response->init(nullptr, RS_PARAMS_INVALID);
    }
    catch (const std::exception& e)
    {
        OATPP_LOGE("D1NoticeController", "Notice request failed: %s", e.what());
        response->init(nullptr, RS_SERVER_ERROR);
    }
    return response;
}
