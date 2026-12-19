#pragma once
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
#ifndef _CONTACT_CUSTOMER_SUBMIT_DTO_
#define _CONTACT_CUSTOMER_SUBMIT_DTO_

#include "../../GlobalInclude.h"
#include <algorithm>
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Contact customer message body, field names follow the c8 group contract.
 * The login user is identified by the token, only the message content is submitted.
 */
class ContactCustomerSubmitDTO : public oatpp::DTO
{
	DTO_INIT(ContactCustomerSubmitDTO, DTO);
	// Message content
	API_DTO_FIELD_REQUIRE(String, content, ZH_WORDS_GETTER("my.field.contactContent"), true);
public:
	// Sample values for Swagger mock
	ContactCustomerSubmitDTO()
	{
		this->content = u8"请问车辆定位不准确应该怎么处理？";
	}
	/**
	 * Basic validation, called by controller before service invocation.
	 * @return empty string if valid, otherwise error message
	 */
	std::string validate() const
	{
		const std::string text = content ? content.getValue("") : "";
		if (text.empty() || std::all_of(text.begin(), text.end(), [](unsigned char ch) {
			return std::isspace(ch) != 0;
		}))
		{
			return "contact content is required";
		}
		if (text.size() > 500)
		{
			return "contact content exceeds 500 characters";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CONTACT_CUSTOMER_SUBMIT_DTO_
