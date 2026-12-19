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
#ifndef _FEEDBACK_SUBMIT_DTO_
#define _FEEDBACK_SUBMIT_DTO_

#include "../../GlobalInclude.h"
#include <algorithm>
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Feedback submit body, field names follow the c8 group contract.
 */
class FeedbackSubmitDTO : public oatpp::DTO
{
	DTO_INIT(FeedbackSubmitDTO, DTO);
	// Feedback content
	API_DTO_FIELD_REQUIRE(String, content, ZH_WORDS_GETTER("my.field.feedbackContent"), true);
	// Feedback image url list, at most 6
	API_DTO_FIELD_DEFAULT(List<String>, imageUrlList, ZH_WORDS_GETTER("my.field.imageUrlList"));
public:
	// Sample values for Swagger mock
	FeedbackSubmitDTO()
	{
		this->content = u8"运单列表加载比较慢，希望优化一下";
		this->imageUrlList = {};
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
			return "feedback content is required";
		}
		if (text.size() > 140)
		{
			return "feedback content exceeds 140 characters";
		}
		if (!imageUrlList)
		{
			return "";
		}
		if (imageUrlList->size() > 6)
		{
			return "feedback image count exceeds 6";
		}
		std::size_t serializedLength = 2;
		for (const auto& item : *imageUrlList)
		{
			const std::string url = item ? item.getValue("") : "";
			if (url.empty())
			{
				return "feedback image url cannot be empty";
			}
			serializedLength += url.size() + 4;
		}
		if (serializedLength > 500)
		{
			return "feedback images exceed storage limit";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FEEDBACK_SUBMIT_DTO_
