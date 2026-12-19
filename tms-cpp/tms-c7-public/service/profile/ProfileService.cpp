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
#include "ProfileService.h"
#include "dao/profile/FeedbackDAO.h"
#include "dao/profile/SystemConfigDAO.h"
#include "domain/dto/PayloadDTO.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

#include <charconv>
#include <stdexcept>
#include <string>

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

    // 序列化反馈图片 URL 列表为 JSON 数组字符串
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
}

UserAgreementDTO::Wrapper ProfileService::queryUserAgreement()
{
    const auto config = SystemConfigDAO().selectByKey("user_agreement");
    if (!config)
        return nullptr;
    auto dto = UserAgreementDTO::createShared();
    dto->type = "user_agreement";
    dto->content = config->getConfigValue();
    return dto;
}

PrivacyPolicyDTO::Wrapper ProfileService::queryPrivacyPolicy()
{
    const auto config = SystemConfigDAO().selectByKey("privacy_agreement");
    if (!config)
        return nullptr;
    auto dto = PrivacyPolicyDTO::createShared();
    dto->type = "privacy";
    dto->content = config->getConfigValue();
    return dto;
}

std::string ProfileService::addFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& creator)
{
    if (!dto)
    {
        throw std::invalid_argument("request body is required");
    }
    const std::string error = dto->validate();
    if (!error.empty())
    {
        throw std::invalid_argument(error);
    }
    return insertFeedback(dto->content.getValue(""), serializeImageUrls(dto->imageUrlList), creator);
}

std::string ProfileService::addCustomerService(const CustomerServiceDTO::Wrapper& dto, const PayloadDTO& creator)
{
    if (!dto)
    {
        throw std::invalid_argument("request body is required");
    }
    const std::string error = dto->validate();
    if (!error.empty())
    {
        throw std::invalid_argument(error);
    }
    return insertFeedback(dto->content.getValue(""), "", creator);
}

std::string ProfileService::insertFeedback(const std::string& content, const std::string& attachment,
    const PayloadDTO& creator)
{
    const auto id = creator.getId();
    const auto name = creator.getUsername();
    const auto userType = creator.getUserType();
    uint64_t creatorId = 0;
    const auto* end = id.data() + id.size();
    const auto parsed = std::from_chars(id.data(), end, creatorId);
    if (parsed.ec != std::errc{} || parsed.ptr != end || creatorId == 0)
    {
        throw std::invalid_argument("user id is invalid");
    }
    if (name.empty() || userType < 1 || userType > 3)
    {
        throw std::invalid_argument("user payload is invalid");
    }

    FeedbackDAO dao;
    uint64_t departmentId = 0;
    // 司机与货主账号无所属部门；员工账号需校验部门存在
    if (userType == 1)
    {
        const auto employeeDepartment = dao.selectEmployeeDepartment(creatorId);
        if (!employeeDepartment || *employeeDepartment == 0)
        {
            throw std::runtime_error("employee department was not found");
        }
        departmentId = *employeeDepartment;
    }

    FeedbackDO feedback;
    const auto feedbackId = SnowFlake::getInstance()->nextId();
    const std::string now = SimpleDateTimeFormat::format();
    feedback.setFeedbackId(feedbackId);
    feedback.setCreateUserId(creatorId);
    feedback.setCreateUserName(name);
    feedback.setDepartmentId(departmentId);
    feedback.setCreateUserType(userType);
    feedback.setCreateUserTypeDesc(creator.getUserTypeDesc());
    feedback.setFeedbackContent(content);
    if (!attachment.empty())
    {
        feedback.setFeedbackAttachment(attachment);
    }
    feedback.setCreateTime(now);
    feedback.setUpdateTime(now);

    dao.getSqlSession()->setCharset("utf8mb4");
    if (dao.insert(feedback) != 1)
    {
        throw std::runtime_error("feedback insert failed");
    }
    return std::to_string(feedbackId);
}
