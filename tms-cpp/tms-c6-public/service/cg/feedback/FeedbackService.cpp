/* Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License. */
#include "stdafx.h"
#include "FeedbackService.h"
#include "dao/cg/feedback/FeedbackDAO.h"
#include "id/SnowFlake.h"
#include <cstdint>
#include <stdexcept>
#include <string>

std::string FeedbackService::submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
    if (!dto)
    {
        throw std::invalid_argument("request body is required");
    }
    const auto error = dto->validate();
    if (error)
    {
        throw std::invalid_argument(error->c_str());
    }

    return insertFeedback(dto->content ? dto->content->c_str() : "",
                          serializeImageUrls(dto->imageUrlList), payload);
}

std::string FeedbackService::submitMessage(const std::string& content, const PayloadDTO& payload)
{
    if (content.size() > 500)
    {
        throw std::invalid_argument("contact content exceeds 500 characters");
    }
    return insertFeedback(content, "", payload);
}

std::string FeedbackService::insertFeedback(const std::string& content, const std::string& imageUrls,
                                            const PayloadDTO& payload)
{
    const std::string idText = payload.getId();
    if (idText.empty() || idText.find_first_not_of("0123456789") != std::string::npos)
    {
        throw std::invalid_argument("user id is invalid");
    }
    const int64_t userId = std::stoll(idText);
    if (userId <= 0)
    {
        throw std::invalid_argument("user id is invalid");
    }

    FeedbackDAO dao;
    int64_t departmentId = 0;
    if (payload.getUserType() == 1)
    {
        // Employee feedback is filed under the department on record.
        auto employees = dao.selectEmployee(userId);
        if (employees.empty() || employees.front().getDepartmentId() <= 0)
        {
            throw std::runtime_error("employee department was not found");
        }
        departmentId = employees.front().getDepartmentId();
    }

    FeedbackDO data;
    data.setFeedbackId(SnowFlake::getInstance()->nextId());
    data.setFeedbackContent(content);
    // The DO getters dereference a shared_ptr, so every mapped column must be
    // assigned even when the value is empty.
    data.setFeedbackAttachment(imageUrls);
    data.setCreateUserId(userId);
    data.setCreateUserName(payload.getUsername());
    data.setDepartmentId(departmentId);
    data.setCreateUserType(payload.getUserType());
    data.setCreateUserTypeDesc(payload.getUserTypeDesc());

    if (!dao.insertFeedback(data))
    {
        throw std::runtime_error("feedback insert failed");
    }
    return std::to_string(data.getFeedbackId());
}

std::string FeedbackService::serializeImageUrls(const oatpp::List<oatpp::String>& imageUrlList)
{
    if (!imageUrlList || imageUrlList->empty())
    {
        return "";
    }

    std::string result = "[";
    bool first = true;
    for (const auto& url : *imageUrlList)
    {
        if (!first)
        {
            result += ",";
        }
        result += "\"" + escapeJsonString(url ? url->c_str() : "") + "\"";
        first = false;
    }
    result += "]";
    return result;
}

std::string FeedbackService::escapeJsonString(const std::string& text)
{
    std::string result;
    result.reserve(text.size());
    for (char c : text)
    {
        switch (c)
        {
        case '\\': result += "\\\\"; break;
        case '"': result += "\\\""; break;
        case '\n': result += "\\n"; break;
        case '\r': result += "\\r"; break;
        case '\t': result += "\\t"; break;
        default: result += c; break;
        }
    }
    return result;
}
