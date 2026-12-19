#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/26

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

#include <algorithm>
#include <charconv>
#include <string>
#include <string_view>

#include "ApiHelper.h"
#include "domain/vo/NoDataJsonVO.h"
#include "service/vehicle/VehicleManagementService.h"

namespace vehicleManagementRequest {

using ApiController = oatpp::web::server::api::ApiController;
using Status = oatpp::web::protocol::http::Status;

inline bool isValidUtf8(std::string_view text)
{
    std::size_t index = 0;
    while (index < text.size())
    {
        const auto first = static_cast<unsigned char>(text[index++]);
        if (first <= 0x7F)
            continue;
        if (first < 0xC2 || first > 0xF4)
            return false;
        const std::size_t continuationBytes = first <= 0xDF ? 1 : first <= 0xEF ? 2 : 3;
        if (text.size() - index < continuationBytes)
            return false;
        const auto second = static_cast<unsigned char>(text[index]);
        if ((first == 0xE0 && second < 0xA0) || (first == 0xED && second >= 0xA0) ||
            (first == 0xF0 && second < 0x90) || (first == 0xF4 && second >= 0x90))
            return false;
        for (std::size_t count = 0; count < continuationBytes; ++count)
        {
            if ((static_cast<unsigned char>(text[index++]) & 0xC0) != 0x80)
                return false;
        }
    }
    return true;
}

inline bool hasValidJsonNumbers(std::string_view text)
{
    std::size_t index = 0;
    const auto at = [&] { return index < text.size() ? text[index] : '\0'; };
    const auto isDigit = [](char ch) { return ch >= '0' && ch <= '9'; };
    const auto consumeDigits = [&] {
        const auto start = index;
        while (isDigit(at()))
            ++index;
        return index != start;
    };

    // PicoJSON 还接受某些不符合 JSON 规范的数字写法，例如带前导零的整数。
    while (index < text.size())
    {
        if (at() == '"')
        {
            ++index;
            while (index < text.size() && at() != '"')
            {
                if (at() == '\\' && index + 1 < text.size())
                    ++index;
                ++index;
            }
            if (index < text.size())
                ++index;
            continue;
        }
        if (at() != '-' && !isDigit(at()))
        {
            ++index;
            continue;
        }
        if (at() == '-')
            ++index;
        if (at() == '0')
        {
            ++index;
            if (isDigit(at()))
                return false;
        }
        else if (!consumeDigits())
            return false;
        if (at() == '.')
        {
            ++index;
            if (!consumeDigits())
                return false;
        }
        if (at() == 'e' || at() == 'E')
        {
            ++index;
            if (at() == '+' || at() == '-')
                ++index;
            if (!consumeDigits())
                return false;
        }
    }
    return true;
}

inline picojson::value readJsonObject(const oatpp::String& body)
{
    if (!body || body->empty() || !isValidUtf8(*body.get()) || !hasValidJsonNumbers(*body.get()))
        return {};
    const auto& text = *body.get();
    picojson::value json;
    std::string error;
    const auto end = picojson::parse(json, text.data(), text.data() + text.size(), &error);
    if (!error.empty() || !json.is<picojson::object>() ||
        std::find_if(end, text.data() + text.size(), [](char ch) {
            return ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n';
        }) != text.data() + text.size())
        return {};
    return json;
}

inline std::shared_ptr<CustomerAuthorizeObject> authorizeWrite(ApiController& controller,
                                                               const ApiController::IncomingRequest& request)
{
    return std::static_pointer_cast<CustomerAuthorizeObject>(controller.handleDefaultAuthorization(
        request.getHeader(oatpp::web::protocol::http::Header::AUTHORIZATION)));
}

inline void describeWriteAuthorization(oatpp::web::server::api::Endpoint::Info& info)
{
    info.authorization = "Bearer";
    info.headers.add<oatpp::String>(oatpp::web::protocol::http::Header::AUTHORIZATION).description = info.authorization;
}

template<class Integer>
bool parseUnsignedDecimal(const oatpp::String& text, Integer& value)
{
    if (!text || text->empty() || text->front() < '0' || text->front() > '9')
        return false;
    const auto end = text->data() + text->size();
    const auto result = std::from_chars(text->data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

inline bool hasEnterpriseAccess(const PayloadDTO& payload)
{
    constexpr int EMPLOYEE_USER_TYPE = 1;
    return payload.getUserType() == EMPLOYEE_USER_TYPE && payload.getEnterpriseId() > 0;
}

inline bool hasOperator(const PayloadDTO& payload)
{
    std::int64_t id = 0;
    return hasEnterpriseAccess(payload) && parseUnsignedDecimal(oatpp::String(payload.getId()), id) && id > 0;
}

inline int readAuditStatus(const picojson::value& json)
{
    const auto& status = json.get("auditStatus");
    if (!status.is<std::int64_t>())
        return 0;
    const auto value = status.get<std::int64_t>();
    return value == 2 || value == 3 ? static_cast<int>(value) : 0;
}

inline NoDataJsonVO::Wrapper createError(const Status& status, const char* messageKey)
{
    auto response = NoDataJsonVO::createShared();
    int code = status.code;
    if (status == Status::CODE_400)
        code = RS_PARAMS_INVALID.getCode();
    else if (status == Status::CODE_500)
        code = RS_SERVER_ERROR.getCode();
    response->init(ResultStatus(ZH_WORDS_GETTER(messageKey), code));
    return response;
}

inline std::shared_ptr<ApiController::OutgoingResponse> errorResponse(
    ApiController& controller, const Status& status, const char* messageKey)
{
    return controller.createDtoResponse(status, createError(status, messageKey));
}

template<class Action>
std::shared_ptr<ApiController::OutgoingResponse> execute(ApiController& controller, Action action)
{
    try
    {
        return controller.createDtoResponse(Status::CODE_200, action());
    }
    catch (const VehicleManagementError& error)
    {
        switch (error.getReason())
        {
        case VehicleManagementFailure::VehicleNotFound:
            return errorResponse(controller, Status::CODE_404, "vehicle.management.not-found");
        case VehicleManagementFailure::TrailerNotFound:
            return errorResponse(controller, Status::CODE_404, "trailer.management.not-found");
        case VehicleManagementFailure::ValidWaybillExists:
            return errorResponse(controller, Status::CODE_409, "vehicle.management.has-waybill");
        case VehicleManagementFailure::AuditStatusConflict:
            return errorResponse(controller, Status::CODE_409, "vehicle.management.audit-conflict");
        case VehicleManagementFailure::VehicleChanged:
            return errorResponse(controller, Status::CODE_409, "vehicle.management.changed");
        }
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("VehicleManagement", "%s", error.what());
    }
    return errorResponse(controller, Status::CODE_500, "vehicle.management.server-error");
}

inline void addErrorExample(oatpp::web::server::api::Endpoint::Info& info, const Status& status, const char* messageKey)
{
    info.addResponse<NoDataJsonVO::Wrapper>(status, "application/json").addExample("error", createError(status, messageKey));
}

} // vehicleManagementRequest 命名空间
