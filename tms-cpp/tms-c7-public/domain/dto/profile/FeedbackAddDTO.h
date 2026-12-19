#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/20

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
#ifndef PROFILE_FEEDBACK_ADDDTO_H
#define PROFILE_FEEDBACK_ADDDTO_H

#include "../../GlobalInclude.h"

#include <algorithm>
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackAddDTO : public oatpp::DTO
{
    DTO_INIT(FeedbackAddDTO, DTO);

    // 反馈内容
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = ZH_WORDS_GETTER("profile.field.feedback-content");
        info->required = true;
    }

    // 反馈图片地址列表
    DTO_FIELD(oatpp::List<oatpp::String>, imageUrlList);
    DTO_FIELD_INFO(imageUrlList) {
        info->description = ZH_WORDS_GETTER("profile.field.feedback-image-list");
    }

    std::string validate() const
    {
        const std::string text = content ? content.getValue("") : "";
        if (text.empty() || std::all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "feedback content is required";
        }
        const auto charCount = std::count_if(text.begin(), text.end(),
            [](unsigned char byte) { return (byte & 0xC0) != 0x80; });
        if (charCount > 140 || text.size() > 500)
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

#endif // PROFILE_FEEDBACK_ADDDTO_H
