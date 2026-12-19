/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/12/12 22:00:00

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
#include "../../dao/my/FeedbackDAO.h"
#include "id/SnowFlake.h"
#include "SimpleDateTimeFormat.h"
#include <stdexcept>

namespace
{
	// Escape a string so it can be embedded into the JSON array stored in t_feedback.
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

	// Serialize image urls into a JSON array string, the column stores one varchar.
	std::string serializeImageUrls(const oatpp::List<oatpp::String>& imageUrlList)
	{
		if (!imageUrlList || imageUrlList->empty())
			return "";
		std::string result = "[";
		bool isFirst = true;
		for (const auto& item : *imageUrlList)
		{
			if (!isFirst)
				result += ",";
			isFirst = false;
			result += "\"" + escapeJsonString(item ? item.getValue("") : "") + "\"";
		}
		result += "]";
		return result;
	}

	// Parse the numeric user id carried by the token.
	uint64_t parseUserId(const std::string& userId)
	{
		if (userId.empty())
			throw std::invalid_argument("user id is missing");
		try
		{
			std::size_t parsed = 0;
			const uint64_t value = std::stoull(userId, &parsed);
			if (parsed != userId.size() || value == 0)
				throw std::invalid_argument("user id is invalid");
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

	// Map user type to a readable description when the token does not provide one.
	std::string resolveUserTypeDesc(const PayloadDTO& payload)
	{
		if (!payload.getUserTypeDesc().empty())
			return payload.getUserTypeDesc();
		switch (payload.getUserType())
		{
		case 1:
			return u8"员工";
		case 2:
			return u8"司机";
		case 3:
			return u8"管理员";
		default:
			return u8"用户";
		}
	}
}

std::string FeedbackService::submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
	return insertFeedback(dto->content.getValue(""), serializeImageUrls(dto->imageUrlList), payload);
}

std::string FeedbackService::submitContactMessage(const ContactCustomerSubmitDTO::Wrapper& dto,
	const PayloadDTO& payload)
{
	return insertFeedback(dto->content.getValue(""), "", payload);
}

std::string FeedbackService::insertFeedback(const std::string& content, const std::string& attachment,
	const PayloadDTO& payload)
{
	// 1. convert DTO and login payload into the data object
	FeedbackDO data;
	data.setFeedbackId(SnowFlake::getInstance()->nextId());
	data.setFeedbackContent(content);
	data.setFeedbackAttachment(attachment);
	data.setCreateUserId(parseUserId(payload.getId()));
	data.setCreateUserName(payload.getUsername().empty() ? std::string(u8"未知用户") : payload.getUsername());
	// The token does not carry department id, 0 means unknown, it can be enriched later.
	data.setDepartmentId(0);
	data.setCreateUserType(payload.getUserType());
	data.setCreateUserTypeDesc(resolveUserTypeDesc(payload));
	const std::string now = SimpleDateTimeFormat::format();
	data.setCreateTime(now);
	data.setUpdateTime(now);

	// 2. save and return the generated id, the c8 contract uses a string payload
	FeedbackDAO dao;
	if (dao.insertFeedback(data) <= 0)
		throw std::runtime_error("insert feedback failed");
	return std::to_string(data.getFeedbackId());
}
