/*
 Copyright Zero One Star. All rights reserved.
 @Author: liwo
 @Date: 2026/12/13 12:40:00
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
#include "ContactCustomerService.h"
#include "../../dao/my_dao/contact_customer_dao.h"
#include <atomic>
#include <chrono>
#include <ctime>

namespace
{
	std::string nowString()
	{
		const std::time_t now = std::time(nullptr);
		std::tm tmValue{};
#ifdef _WIN32
		localtime_s(&tmValue, &now);
#else
		localtime_r(&now, &tmValue);
#endif
		char buffer[32] = { 0 };
		std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tmValue);
		return std::string(buffer);
	}

	uint64_t nextId()
	{
		static std::atomic<uint64_t> sequence{ 0 };
		const uint64_t timestamp = static_cast<uint64_t>(
			std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::system_clock::now().time_since_epoch()).count());
		const uint64_t suffix = sequence.fetch_add(1) & 0xFFFFF;
		return (timestamp << 20) | suffix;
	}

	uint64_t parseUserId(const std::string& userId)
	{
		if (userId.empty()) return 0;
		try
		{
			std::size_t parsed = 0;
			const uint64_t value = std::stoull(userId, &parsed);
			return parsed == userId.size() ? value : 0;
		}
		catch (...)
		{
			return 0;
		}
	}
}

std::string ContactCustomerService::submit(const ContactCustomerSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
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

	ContactCustomerDO data;
	data.setContactId(nextId());
	data.setContactName(dto->name ? dto->name.getValue("") : "");
	data.setContactPhone(dto->phone ? dto->phone.getValue("") : "");
	data.setContactContent(dto->content.getValue(""));
	data.setCreateUserId(parseUserId(payload.getId()));
	data.setCreateUserName(payload.getUsername().empty() ? "unknown" : payload.getUsername());
	data.setCreateUserType(1);
	data.setCreateUserTypeDesc("user");

	const std::string now = nowString();
	data.setCreateTime(now);
	data.setUpdateTime(now);

	ContactCustomerDAO dao;
	if (dao.insertContactCustomer(data) != 1)
	{
		throw std::runtime_error("contact customer insert failed");
	}
	return std::to_string(data.getContactId());
}
