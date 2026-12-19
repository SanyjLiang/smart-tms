#pragma once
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
#ifndef _CONTACT_CUSTOMER_DTO_HPP_
#define _CONTACT_CUSTOMER_DTO_HPP_

#include "../../GlobalInclude.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include <algorithm>
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

//联系客服提交参数，与线上 /app/common/mine/add-customer-service 一致（必填仅 content）
class ContactCustomerSubmitDTO : public oatpp::DTO
{
	DTO_INIT(ContactCustomerSubmitDTO, DTO);

	//联系人姓名，选填（线上文档未要求，兼容老调用方）
	DTO_FIELD(oatpp::String, name);
	DTO_FIELD_INFO(name)
	{
		info->description = "contact name, optional";
		info->required = false;
	}

	//联系电话，选填
	DTO_FIELD(oatpp::String, phone);
	DTO_FIELD_INFO(phone)
	{
		info->description = "contact phone, optional";
		info->required = false;
	}

	//留言内容，必填
	DTO_FIELD(oatpp::String, content);
	DTO_FIELD_INFO(content)
	{
		info->description = "contact content, required";
		info->required = true;
	}

public:
	std::string validate() const
	{
		const std::string text = content ? content.getValue("") : "";
		if (text.empty() || std::all_of(text.begin(), text.end(), [](unsigned char ch) {
			return std::isspace(ch) != 0;
		}))
		{
			return "contact content is required";
		}
		if (utf8Length(text) > 500)
		{
			return "contact content exceeds 500 characters";
		}
		const std::string nameText = name ? name.getValue("") : "";
		if (utf8Length(nameText) > 64)
		{
			return "contact name exceeds 64 characters";
		}
		const std::string phoneText = phone ? phone.getValue("") : "";
		if (utf8Length(phoneText) > 32)
		{
			return "contact phone exceeds 32 characters";
		}
		return "";
	}

private:
	static std::size_t utf8Length(const std::string& text)
	{
		std::size_t length = 0;
		for (unsigned char ch : text)
		{
			if ((ch & 0xC0) != 0x80) ++length;
		}
		return length;
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CONTACT_CUSTOMER_DTO_HPP_
