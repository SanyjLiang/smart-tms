#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/03 14:58:34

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


#ifndef _FEEDBACK_DTO_
#define _FEEDBACK_DTO_
#include <algorithm>
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Client input for feedback submission.
 */
class FeedbackAddDTO : public oatpp::DTO
{
	DTO_INIT(FeedbackAddDTO, DTO);
	API_DTO_FIELD_REQUIRE(String, content, ZH_WORDS_GETTER("my.feedback.feedback_content"), true);
	API_DTO_FIELD_DEFAULT(List<String>, imageUrlList, ZH_WORDS_GETTER("my.feedback.feedback_attachment"));

	std::string validate() const
	{
		if (!content || content->find_first_not_of(" \t\r\n\f\v") == std::string::npos) {
			return ZH_WORDS_GETTER("my.feedback.validation.contentRequired");
		}
		if (exceedsFieldLimit(*content)) {
			return ZH_WORDS_GETTER("my.feedback.validation.contentTooLong");
		}
		if (imageUrlList && std::any_of(imageUrlList->begin(), imageUrlList->end(), [](const String& url) { return !url || exceedsFieldLimit(*url); })) {
			return ZH_WORDS_GETTER("my.feedback.validation.attachmentTooLong");
		}
		return {};
	}

private:
	static bool exceedsFieldLimit(const std::string& value)
	{
		constexpr int MAX_FIELD_LENGTH = 500;
		// Each UTF-8 code point has exactly one non-continuation byte.
		return std::count_if(value.begin(), value.end(), [](unsigned char byte) {
			return (byte & 0xC0) != 0x80;
		}) > MAX_FIELD_LENGTH;
	}
};

class FeedbackDTO : public FeedbackAddDTO
{
	DTO_INIT(FeedbackDTO, FeedbackAddDTO);
	DTO_FIELD(String, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("my.feedback.id");
	}
};
#include OATPP_CODEGEN_END(DTO)
#endif // !_FEEDBACK_DTO_
