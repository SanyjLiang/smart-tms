#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yourname
 @Date: 2026/11/19 21:00:00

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
#include "../../GlobalInclude.h"
#include <algorithm>
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

//意见反馈提交参数，与线上 /app/common/mine/add-feedback 保持一致：
//改为 JSON 提交，图片不再走二进制流，而是先上传拿到 URL 再传列表
class FeedbackSubmitDTO : public oatpp::DTO
{
    DTO_INIT(FeedbackSubmitDTO, DTO);

    //反馈内容，必填
    DTO_FIELD(String, content);
    DTO_FIELD_INFO(content) {
        info->description = "Feedback content, required"; //意见反馈内容，必填
        info->required = true;
    }

    //反馈图片地址列表，选填
    DTO_FIELD(oatpp::List<oatpp::String>, imageUrlList);
    DTO_FIELD_INFO(imageUrlList) {
        info->description = "Feedback image url list, optional"; //反馈图片URL列表，可选
        info->required = false;
    }

public:
    //返回空串表示校验通过，否则返回错误原因
    std::string validate() const
    {
        const std::string text = content ? content.getValue("") : "";
        if (text.empty() || std::all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "feedback content is required";
        }
        if (utf8Length(text) > 500)
        {
            return "feedback content exceeds 500 characters";
        }

        if (!imageUrlList) return "";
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
        //feedback_attachment 字段长度为 varchar(500)
        if (serializedLength > 500)
        {
            return "feedback images exceed storage limit";
        }
        return "";
    }

private:
    //按 UTF-8 字符数统计，避免中文被算成 3 个字符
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
#endif
