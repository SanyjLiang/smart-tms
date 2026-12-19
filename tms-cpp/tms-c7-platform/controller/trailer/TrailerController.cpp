/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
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
#include "TrailerController.h"
#include "service/trailer/TrailerWriteService.h"
#include "service/systemlog/SystemLogService.h"
#include "oatpp/core/parser/ParsingError.hpp"

#include <algorithm>
#include <cctype>
#include <limits>
#include <charconv>
#include <cmath>
#include <type_traits>

namespace {

constexpr int MAX_SHORTHAND_LENGTH = 100;
constexpr int MAX_AUDIT_REMARK_LENGTH = 140;

template<class Integer>
bool readOptionalInteger(const TrailerController::QueryParams& params, const char* key, Integer& value)
{
    if (params.getAll().count(key) > 1)
        return false;
    const auto text = params.get(key);
    return !text || vehicleManagementRequest::parseUnsignedDecimal(text, value);
}

bool readQueryText(const TrailerController::QueryParams& params, const char* key, oatpp::String& value)
{
    if (params.getAll().count(key) > 1)
        return false;
    auto raw = params.get(key).getValue("");
    for (std::size_t i = 0; i < raw.size(); ++i)
    {
        if (raw[i] == '%' && (raw.size() - i < 3 ||
            !std::isxdigit(static_cast<unsigned char>(raw[i + 1])) ||
            !std::isxdigit(static_cast<unsigned char>(raw[i + 2]))))
            return false;
    }
    std::replace(raw.begin(), raw.end(), '+', ' ');
    auto decoded = URIUtil::urlDecode(raw);
    if (!vehicleManagementRequest::isValidUtf8(decoded))
        return false;
    value = decoded.find_first_not_of(" \t\r\n") == std::string::npos ? std::string{} : decoded;
    return true;
}

bool isBlank(const oatpp::String& text)
{
    return !text || text->find_first_not_of(" \t\r\n") == std::string::npos;
}

bool hasValidFileKeys(const oatpp::List<VehicleFileReferenceDTO::Wrapper>& attachments)
{
    if (!attachments)
    {
        return true;
    }

    return std::all_of(attachments->begin(), attachments->end(),
                       [](const auto& file) { return file && !isBlank(file->fileKey); });
}

// UTF-8 的后续字节不单独计入字符数。
std::size_t countCharacters(const oatpp::String& text)
{
    return std::count_if(text->begin(), text->end(),
                         [](unsigned char byte) { return (byte & 0xC0) != 0x80; });
}

bool exceedsLength(const oatpp::String& value, std::size_t limit)
{
    return value && countCharacters(value) > limit;
}

bool isValidOptionalDate(const oatpp::String& value)
{
    if (!value || value->empty()) return true;
    const auto& date = *value;
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;

    const auto parsePart = [&date](std::size_t offset, std::size_t length) {
        const auto start = date.data() + offset;
        const auto end = start + length;
        unsigned int part = 0;
        const auto result = std::from_chars(start, end, part);
        return result.ec == std::errc{} && result.ptr == end ? part : 0u;
    };
    const auto year = parsePart(0, 4);
    const auto month = parsePart(5, 2);
    const auto day = parsePart(8, 2);
    constexpr unsigned int DAYS_PER_MONTH[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year < 1000 || month == 0 || month > 12 || day == 0) return false;
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    return day <= DAYS_PER_MONTH[month - 1] + (month == 2 && leap ? 1u : 0u);
}

bool isValidOptionalMass(const oatpp::Float64& value)
{
    if (!value) return true;
    const double mass = value.getValue(0.0);
    if (!std::isfinite(mass) || mass < 0.0 || mass > 9999999.99) return false;
    const double scaled = mass * 100.0;
    return std::abs(scaled - std::round(scaled)) < 0.000001;
}

bool isValidTrailerAttachment(const oatpp::List<VehicleFileReferenceDTO::Wrapper>& files, std::size_t keyLimit)
{
    if (!files || files->empty()) return true;
    return files->size() == 1 && hasValidFileKeys(files) &&
        !exceedsLength(files->front()->fileKey, keyLimit);
}

void fillTrailerFormExample(TrailerAddDTO& trailer)
{
    trailer.shorthandCode = "G23";
    trailer.businessMode = 1;
    trailer.bracketNo = ZH_WORDS_GETTER("trailer.example.bracket-no");
    trailer.type = ZH_WORDS_GETTER("trailer.example.type");
    trailer.plateColorCode = 2;
    trailer.tonnage = 28000.0;
    trailer.registerTime = "2026-03-28";
    trailer.issueTime = "2026-03-30";

    // 附件示例使用上传成功后返回的文件引用。
    auto license = VehicleFileReferenceDTO::createShared();
    license->fileKey = "trailer/licence-front.jpg";
    license->fileName = "licence-front.jpg";
    license->fileType = "jpg";
    trailer.drivingLicenseAttachment->push_back(license);
}

} // 匿名命名空间

template<class Body, class Validate>
std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::handleTrailerRequest(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload, Validate validate)
{
    // 先读完请求体，再校验用户角色，避免提前返回时连接被重置。
    Body body;
    try
    {
        body = request->readBodyToDto<Body>(getDefaultObjectMapper());
    }
    catch (const oatpp::parser::ParsingError&)
    {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("trailer.error.body"));
    }
    if (!body)
    {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("trailer.error.body"));
    }
    if (payload.getUserType() != EMPLOYEE_USER_TYPE)
    {
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("trailer.error.user-type"));
    }

    const auto error = validate(*body.get());
    if (error)
    {
        return handleError(Status::CODE_400, error);
    }
    auto result = NoDataJsonVO::createShared();
    result->init(RS_API_UN_IMPL);
    API_HANDLER_RESP_VO(result);
}

template<class Body, class Validate, class Action>
std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::handleTrailerWrite(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload,
    const char* content, const char* url, const char* method, std::int32_t operateType,
    Validate validate, Action action)
{
    const auto rawBody = request->readBodyToString();
    Body body;
    try {
        if constexpr (std::is_same_v<Body, TrailerModifyDTO::Wrapper>)
        {
            auto raw = rawBody;
            auto json = vehicleManagementRequest::readJsonObject(raw);
            if (!json.is<picojson::object>())
                return handleError(Status::CODE_400, ZH_WORDS_GETTER("trailer.error.body"));
            auto& fields = json.get<picojson::object>();
            const auto id = fields.find("bracketId");
            if (id != fields.end() && id->second.is<std::int64_t>())
            {
                // Normalize the numeric request used by existing clients.
                id->second = picojson::value(std::to_string(id->second.get<std::int64_t>()));
                raw = json.serialize();
            }
            body = getDefaultObjectMapper()->readFromString<Body>(raw);
        }
        else
        {
            body = getDefaultObjectMapper()->readFromString<Body>(rawBody);
        }
    } catch (const oatpp::parser::ParsingError&) {
        return handleError(Status::CODE_400, ZH_WORDS_GETTER("trailer.error.body"));
    }
    if (!body) return handleError(Status::CODE_400, ZH_WORDS_GETTER("trailer.error.body"));
    if (payload.getUserType() != EMPLOYEE_USER_TYPE || payload.getEnterpriseId() <= 0)
        return handleError(Status::CODE_403, ZH_WORDS_GETTER("trailer.error.user-type"));
    const auto error = validate(*body.get());
    if (error) return handleError(Status::CODE_400, error);

    std::int64_t bracketId = 0;
    std::string failReason;
    bool succeeded = false;
    std::shared_ptr<OutgoingResponse> errorResponse;
    try {
        bracketId = action(*body.get());
        if (bracketId > 0) {
            succeeded = true;
        } else {
            failReason = "Trailer not found";
            errorResponse = handleError(Status::CODE_404, "Trailer not found");
        }
    } catch (const std::invalid_argument& e) {
        failReason = e.what();
        errorResponse = handleError(Status::CODE_403, "Invalid authenticated user or enterprise");
    } catch (const std::exception& e) {
        std::cerr << "Trailer write failed: " << e.what() << std::endl;
        failReason = e.what();
        errorResponse = handleError(Status::CODE_500, "Trailer write failed");
    }
    // 向系统日志服务上报操作日志和单据日志
    SystemLogService().addOperateLog(payload, u8"挂车", content, url, method,
        rawBody ? *rawBody : std::string(), succeeded, failReason);
    if (succeeded) {
        SystemLogService().addDataTracerLog(payload, 5,
            static_cast<uint64_t>(bracketId), operateType, content);
        API_HANDLER_RESP_VO(createTrailerSuccessResponse());
    }
    return errorResponse;
}

std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::handleAddTrailer(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload)
{
    return handleTrailerWrite<TrailerAddDTO::Wrapper>(request, payload,
        u8"新增挂车", "/trailer/add-trailer", "POST", 1, validateTrailerForm,
        [&payload](const TrailerAddDTO& form) { return TrailerWriteService().add(form, payload); });
}

std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::handleModifyTrailer(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload)
{
    return handleTrailerWrite<TrailerModifyDTO::Wrapper>(request, payload,
        u8"修改挂车", "/trailer/modify-trailer", "PUT", 2, validateModifyTrailer,
        [&payload](const TrailerModifyDTO& form) -> std::int64_t {
            if (!TrailerWriteService().modify(form, payload)) return 0;
            std::int64_t bracketId = 0;
            if (form.bracketId) {
                std::from_chars(form.bracketId->data(), form.bracketId->data() + form.bracketId->size(), bracketId);
            }
            return bracketId;
        });
}

std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::execAuditTrailer(
    const std::shared_ptr<IncomingRequest>& request)
{
    using namespace vehicleManagementRequest;
    const auto body = request->readBodyToString();
    const auto auth = authorizeWrite(*this, *request);
    const auto& payload = auth->getPayload();
    const auto json = readJsonObject(body);
    if (!json.is<picojson::object>())
        return errorResponse(*this, Status::CODE_400, "trailer.error.body");
    if (!hasOperator(payload))
        return errorResponse(*this, Status::CODE_403, "vehicle.management.forbidden");
    auto dto = TrailerAuditDTO::createShared();
    const auto& id = json.get("bracketId");
    if (id.is<std::int64_t>())
        dto->bracketId = id.get<std::int64_t>();
    dto->auditStatus = readAuditStatus(json);
    const auto& remark = json.get("auditRemark");
    if (remark.is<std::string>())
        dto->auditRemark = remark.get<std::string>();
    else if (!remark.is<picojson::null>())
        return errorResponse(*this, Status::CODE_400, "trailer.error.body");
    const auto error = validateAuditTrailer(*dto.get());
    if (error)
    {
        auto response = NoDataJsonVO::createShared();
        response->init(ResultStatus(error.getValue(""), RS_PARAMS_INVALID.getCode()));
        return createDtoResponse(Status::CODE_400, response);
    }
    bool succeeded = false;
    auto response = execute(*this, [&] {
        VehicleManagementService().auditTrailer(dto->bracketId, dto->auditStatus, dto->auditRemark.getValue(""), payload);
        succeeded = true;
        return createTrailerSuccessResponse();
    });
    // 向系统日志服务上报操作日志和单据日志
    SystemLogService().addOperateLog(payload, u8"挂车", u8"审核挂车",
        "/trailer/modify-audit", "PUT", body ? *body : std::string(),
        succeeded, succeeded ? std::string() : std::string(u8"操作失败"));
    if (succeeded)
    {
        SystemLogService().addDataTracerLog(payload, 5,
            static_cast<uint64_t>(dto->bracketId.getValue(0)), 4, u8"审核挂车");
    }
    return response;
}

oatpp::String TrailerController::validateTrailerForm(const TrailerAddDTO& trailer)
{
    if (isBlank(trailer.shorthandCode))
    {
        return ZH_WORDS_GETTER("trailer.error.shorthand-code");
    }

    if (countCharacters(trailer.shorthandCode) > MAX_SHORTHAND_LENGTH)
    {
        return ZH_WORDS_GETTER("trailer.error.shorthand-length");
    }

    if (!trailer.businessMode || trailer.businessMode < 1 || trailer.businessMode > 3)
    {
        return ZH_WORDS_GETTER("trailer.error.business-mode");
    }
    if (isBlank(trailer.bracketNo))
    {
        return ZH_WORDS_GETTER("trailer.error.bracket-no");
    }

    if (exceedsLength(trailer.bracketNo, 200) || exceedsLength(trailer.owner, 100) ||
        exceedsLength(trailer.nature, 200) || exceedsLength(trailer.vin, 100) ||
        exceedsLength(trailer.type, 200))
    {
        return ZH_WORDS_GETTER("trailer.error.field-length");
    }
    if (trailer.managerId && trailer.managerId <= 0)
    {
        return ZH_WORDS_GETTER("trailer.error.manager-id");
    }
    if (!isValidOptionalDate(trailer.registerTime) || !isValidOptionalDate(trailer.issueTime))
    {
        return ZH_WORDS_GETTER("trailer.error.date-format");
    }
    if (!isValidOptionalMass(trailer.weight) || !isValidOptionalMass(trailer.tonnage))
    {
        return ZH_WORDS_GETTER("trailer.error.mass-range");
    }
    if (!isValidTrailerAttachment(trailer.drivingLicenseAttachment, 1000) ||
        !isValidTrailerAttachment(trailer.drivingLicenseEctypeAttachment, 255))
    {
        return ZH_WORDS_GETTER("trailer.error.attachment");
    }

    return nullptr;
}

oatpp::String TrailerController::validateModifyTrailer(const TrailerModifyDTO& trailer)
{
    // 修改时用主键定位原记录，车牌号允许随表单更新。
    int64_t id = 0;
    if (!trailer.bracketId || trailer.bracketId->empty())
        return ZH_WORDS_GETTER("trailer.error.bracket-id");
    const auto& text = *trailer.bracketId;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), id);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() || id <= 0)
        return ZH_WORDS_GETTER("trailer.error.bracket-id");
    return validateTrailerForm(trailer);
}

oatpp::String TrailerController::validateAuditTrailer(const TrailerAuditDTO& trailer)
{
    if (!trailer.bracketId || trailer.bracketId <= 0)
    {
        return ZH_WORDS_GETTER("trailer.error.bracket-id");
    }
    if (!trailer.auditStatus ||
        (trailer.auditStatus != AUDIT_APPROVED && trailer.auditStatus != AUDIT_REJECTED))
    {
        return ZH_WORDS_GETTER("trailer.error.audit-status");
    }
    if (trailer.auditRemark && countCharacters(trailer.auditRemark) > MAX_AUDIT_REMARK_LENGTH)
    {
        return ZH_WORDS_GETTER("trailer.error.audit-remark");
    }
    return nullptr;
}

TrailerAddDTO::Wrapper TrailerController::createAddTrailerExample()
{
    auto trailer = TrailerAddDTO::createShared();
    fillTrailerFormExample(*trailer.get());
    return trailer;
}

TrailerModifyDTO::Wrapper TrailerController::createModifyTrailerExample()
{
    auto trailer = TrailerModifyDTO::createShared();
    trailer->bracketId = std::to_string(EXAMPLE_BRACKET_ID);
    fillTrailerFormExample(*trailer.get());
    return trailer;
}

NoDataJsonVO::Wrapper TrailerController::createTrailerSuccessResponse()
{
    // 文档和 HTTP 联调使用同一个成功响应示例。
    auto result = NoDataJsonVO::createShared();
    result->init(RS_SUCCESS);
    return result;
}

std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::execQueryAll(
    const QueryParams& params, const PayloadDTO& payload)
{
    using namespace vehicleManagementRequest;
    if (!hasEnterpriseAccess(payload))
        return errorResponse(*this, Status::CODE_403, "vehicle.management.forbidden");
    auto query = TrailerQuery::createShared();
    auto pageIndex = query->pageIndex.getValue(1);
    auto pageSize = query->pageSize.getValue(10);
    if (!readOptionalInteger(params, "pageIndex", pageIndex) ||
        !readOptionalInteger(params, "pageSize", pageSize) || pageIndex == 0 || pageSize == 0 ||
        pageIndex - 1 > (std::numeric_limits<std::uint64_t>::max)() / pageSize)
        return errorResponse(*this, Status::CODE_400, "trailer.management.pagination");

    std::int32_t businessMode = 0;
    std::int32_t auditStatus = 0;
    if (!readOptionalInteger(params, "businessMode", businessMode) || businessMode > 3 ||
        !readOptionalInteger(params, "auditStatus", auditStatus) || auditStatus > 3 ||
        !readQueryText(params, "keyWords", query->keyWords) || !readQueryText(params, "type", query->type))
        return errorResponse(*this, Status::CODE_400, "trailer.management.filters");

    query->pageIndex = pageIndex;
    query->pageSize = pageSize;
    query->businessMode = businessMode;
    query->auditStatus = auditStatus;
    return execute(*this, [&] {
        auto result = TrailerPageVO::createShared();
        result->success(VehicleManagementService().queryTrailers(*query.get(), payload.getEnterpriseId()));
        return result;
    });
}

std::shared_ptr<TrailerController::OutgoingResponse> TrailerController::execQueryById(
    const QueryParams& params, const PayloadDTO& payload)
{
    using namespace vehicleManagementRequest;
    if (!hasEnterpriseAccess(payload))
        return errorResponse(*this, Status::CODE_403, "vehicle.management.forbidden");
    std::int64_t bracketId = 0;
    if (params.getAll().count("bracketId") != 1 ||
        !parseUnsignedDecimal(params.get("bracketId"), bracketId) || bracketId <= 0)
        return errorResponse(*this, Status::CODE_400, "trailer.error.bracket-id");
    return execute(*this, [&] {
        auto result = TrailerDetailVO::createShared();
        result->success(VehicleManagementService().queryTrailerDetail(bracketId, payload.getEnterpriseId()));
        return result;
    });
}
