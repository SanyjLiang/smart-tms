/*
 Copyright Zero One Star. All rights reserved.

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
#include "FeedbackService.h"

#include "dao/feedback/FeedbackDAO.h"
#include "SimpleDateTimeFormat.h"

#include <atomic>
#include <chrono>

namespace
{
    std::string escapeJsonString(const std::string& value)
    {
        std::string result;
        result.reserve(value.size());
        for (const char ch : value)
        {
            switch (ch)
            {
            case '\\':
                result += "\\\\";
                break;
            case '"':
                result += "\\\"";
                break;
            case '\n':
                result += "\\n";
                break;
            case '\r':
                result += "\\r";
                break;
            case '\t':
                result += "\\t";
                break;
            default:
                result += ch;
                break;
            }
        }
        return result;
    }

    std::string serializeImageUrls(const oatpp::List<oatpp::String>& imageUrlList)
    {
        if (!imageUrlList || imageUrlList->empty())
        {
            return "";
        }
        std::string result = "[";
        bool first = true;
        for (const auto& item : *imageUrlList)
        {
            if (!first)
            {
                result += ",";
            }
            first = false;
            result += "\"" + escapeJsonString(item.getValue("")) + "\"";
        }
        result += "]";
        return result;
    }

    uint64_t nextFeedbackId()
    {
        static std::atomic<uint64_t> sequence{0};
        const uint64_t timestamp = static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count());
        const uint64_t suffix = sequence.fetch_add(1) & 0xFFFFF;
        return (timestamp << 20) | suffix;
    }

    uint64_t parseUserId(const std::string& userId)
    {
        if (userId.empty())
        {
            throw std::invalid_argument("user id is missing");
        }
        try
        {
            std::size_t parsed = 0;
            const uint64_t value = std::stoull(userId, &parsed);
            if (parsed != userId.size() || value == 0)
            {
                throw std::invalid_argument("user id is invalid");
            }
            return value;
        }
        catch (const std::invalid_argument&)
        {
            throw;
        }
        catch (const std::out_of_range&)
        {
            throw std::invalid_argument("user id is invalid");
        }
    }

}

std::string FeedbackService::submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
    const std::string error = dto->validate();
    if (!error.empty())
    {
        throw std::invalid_argument(error);
    }

    return insertFeedback(dto->content.getValue(""), serializeImageUrls(dto->imageUrlList), payload);
}

std::string FeedbackService::submitMessage(const std::string& content, const PayloadDTO& payload)
{
    return insertFeedback(content, "", payload);
}

std::string FeedbackService::insertFeedback(const std::string& content, const std::string& attachment,
    const PayloadDTO& payload)
{
    const uint64_t userId = parseUserId(payload.getId());
    FeedbackDAO dao;
    const uint64_t departmentId =
        payload.getUserType() == 1 ? dao.selectDepartmentIdByUserId(userId) : 0;
    if (payload.getUserType() == 1 && departmentId == 0)
    {
        throw std::runtime_error("employee department was not found");
    }

    FeedbackDO data;
    data.setFeedbackContent(content);
    if (!attachment.empty())
    {
        data.setFeedbackAttachment(attachment);
    }
    data.setCreateUserId(userId);
    data.setCreateUserName(payload.getUsername());
    data.setDepartmentId(departmentId);
    data.setCreateUserType(payload.getUserType());
    data.setCreateUserTypeDesc(payload.getUserTypeDesc());

    const std::string now = SimpleDateTimeFormat::format();
    data.setFeedbackId(nextFeedbackId());
    data.setCreateTime(now);
    data.setUpdateTime(now);

    if (dao.insert(data) != 1)
    {
        throw std::runtime_error("feedback insert failed");
    }
    return std::to_string(data.getFeedbackId());
}


