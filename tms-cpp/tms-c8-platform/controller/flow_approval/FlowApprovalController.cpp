/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 17:35:59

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
#include "FlowApprovalController.h"
#include "ContractValidation.h"
#include "service/flow_approval/FlowApprovalService.h"
#include "service/systemlog/SystemLogService.h"

#include <algorithm>
#include <charconv>
#include <iostream>

namespace {
uint64_t positiveId(const std::string& value, const char* message, const Status& status)
{
    uint64_t id = 0;
    const auto end = value.data() + value.size();
    const auto parsed = std::from_chars(value.data(), end, id);
    OATPP_ASSERT_HTTP(parsed.ec == std::errc{} && parsed.ptr == end &&
        id > 0 && value.front() != '0', status, message);
    return id;
}

uint64_t currentEmployee(const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(payload.getEnterpriseId() > 0 && payload.getUserType() == 1,
        Status::CODE_403, "an employee and enterprise are required");
    return positiveId(payload.getId(), "invalid employee identity", Status::CODE_403);
}

uint64_t readNumber(const std::string& value, uint64_t min, uint64_t max, const char* message)
{
    uint64_t number = 0;
    const auto end = value.data() + value.size();
    const auto parsed = std::from_chars(value.data(), end, number);
    OATPP_ASSERT_HTTP(parsed.ec == std::errc{} && parsed.ptr == end &&
        number >= min && number <= max, Status::CODE_400, message);
    return number;
}
}

PendingApprovalPageJsonVO::Wrapper FlowApprovalController::execQueryPending(
    const QueryParams& params, const PayloadDTO& payload)
{
    const auto employeeId = currentEmployee(payload);
    auto query = PendingApprovalQuery::createShared();
    for (const auto& param : params.getAll())
    {
        const auto key = param.first.toString();
        auto raw = *param.second.getMemoryHandle();
        std::replace(raw.begin(), raw.end(), '+', ' ');
        const auto value = URIUtil::urlDecode(raw);
        if (key == "pageIndex")
        {
            query->pageIndex = readNumber(value, 1, 1000000000, "invalid pageIndex");
        }
        else if (key == "pageSize")
        {
            query->pageSize = readNumber(value, 1, 100, "invalid pageSize");
        }
        else if (key == "flowType")
        {
            query->flowType = static_cast<int32_t>(readNumber(value, 0, 4, "invalid flowType"));
        }
        else if (key == "searchWord")
        {
            query->searchWord = value;
        }
        else if (key == "submitStartDate")
        {
            query->submitStartDate = value;
        }
        else if (key == "submitEndDate")
        {
            query->submitEndDate = value;
        }
        else if (key == "createDate")
        {
            query->createDate = value;
        }
    }

    const auto startDate = query->submitStartDate.getValue("");
    const auto endDate = query->submitEndDate.getValue("");
    const auto createDate = query->createDate.getValue("");
    const auto validMySqlDate = [](const std::string& date) {
        return date.empty() || (date >= "1000-01-01" && c8contract::validDate(date));
    };
    OATPP_ASSERT_HTTP(c8contract::textLength(query->searchWord.getValue("")) <= 200,
        Status::CODE_400, "searchWord is too long");
    OATPP_ASSERT_HTTP(validMySqlDate(startDate) && validMySqlDate(endDate) && validMySqlDate(createDate),
        Status::CODE_400, "dates must be valid MySQL YYYY-MM-DD values");
    OATPP_ASSERT_HTTP(startDate.empty() || endDate.empty() || startDate <= endDate,
        Status::CODE_400, "submitStartDate must not exceed submitEndDate");

    try
    {
        auto page = FlowApprovalService().listPending(
            query, payload.getEnterpriseId(), std::to_string(employeeId));
        auto result = PendingApprovalPageJsonVO::createShared();
        result->init(page, ResultStatus("success"));
        return result;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Pending approval query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "pending approval query failed");
    }
}

ApprovalAuditJsonVO::Wrapper FlowApprovalController::execAudit(
    const ApprovalAuditDTO::Wrapper& dto, const PayloadDTO& payload)
{
    const auto employeeId = currentEmployee(payload);
    OATPP_ASSERT_HTTP(dto && dto->instanceId && dto->currentTaskId && dto->auditStatus,
        Status::CODE_400, "instanceId, currentTaskId and auditStatus are required");
    const uint64_t instanceId = dto->instanceId.getValue(0);
    OATPP_ASSERT_HTTP(instanceId > 0, Status::CODE_400, "instanceId must be a positive bigint");
    const uint64_t taskId = dto->currentTaskId.getValue(0);
    OATPP_ASSERT_HTTP(taskId > 0, Status::CODE_400, "currentTaskId must be a positive bigint");
    const auto status = dto->auditStatus.getValue(0);
    OATPP_ASSERT_HTTP(status == 3 || status == 4, Status::CODE_400, "auditStatus must be 3 or 4");
    const auto remark = dto->auditRemark.getValue("");
    OATPP_ASSERT_HTTP(c8contract::textLength(remark) <= 140, Status::CODE_400,
        "auditRemark is too long");
    if (dto->extData && !dto->extData->empty())
    {
        try
        {
            auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
            auto extra = mapper->readFromString<oatpp::Fields<oatpp::Any>>(dto->extData);
            OATPP_ASSERT_HTTP(extra, Status::CODE_400, "extData must be a JSON object string");
        }
        catch (const oatpp::parser::ParsingError&)
        {
            throw oatpp::web::protocol::http::HttpError(
                Status::CODE_400, "extData must be a JSON object string");
        }
    }

    ApprovalAuditOutcome outcome;
    try
    {
        outcome = FlowApprovalService().audit(
            instanceId, payload.getEnterpriseId(), employeeId, taskId, status, remark);
    }
    catch (const std::exception& error)
    {
        std::cerr << "Approval write failed: " << error.what() << '\n';
        // Report the failed operation to the system log service
        SystemLogService().addOperateLog(payload, u8"\u5BA1\u6279", u8"\u5BA1\u6279\u5355\u636E",
            "/app/platform/flow-approval/audit", "POST", std::string(), false, error.what());
        throw oatpp::web::protocol::http::HttpError(Status::CODE_500, "approval write failed");
    }

    OATPP_ASSERT_HTTP(outcome != ApprovalAuditOutcome::notFound, Status::CODE_404,
        "approval instance was not found");
    OATPP_ASSERT_HTTP(outcome != ApprovalAuditOutcome::forbidden, Status::CODE_403,
        "current employee is not a handler for this task");
    OATPP_ASSERT_HTTP(outcome != ApprovalAuditOutcome::businessConflict, Status::CODE_409,
        "linked business record is missing, ineligible, or does not support audit writeback");
    OATPP_ASSERT_HTTP(outcome == ApprovalAuditOutcome::saved, Status::CODE_409,
        "approval task has changed, finished, or cannot be advanced");

    auto data = ApprovalAuditResultDTO::createShared();
    data->instanceId = dto->instanceId;
    data->submittedAuditStatus = dto->auditStatus;
    data->persisted = true;
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u5BA1\u6279", u8"\u5BA1\u6279\u5355\u636E",
        "/app/platform/flow-approval/audit", "POST", std::string(), true, std::string());
    auto result = ApprovalAuditJsonVO::createShared();
    result->init(data, ResultStatus("success"));
    return result;
}
