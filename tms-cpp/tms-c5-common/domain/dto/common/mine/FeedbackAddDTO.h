#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
 @Date: 2026/11/28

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
#ifndef TMS_C5_COMMON_MINE_FEEDBACK_ADD_DTO_H
#define TMS_C5_COMMON_MINE_FEEDBACK_ADD_DTO_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackAddDTO : public oatpp::DTO
{
    DTO_INIT(FeedbackAddDTO, DTO);
    // The field names follow the c8 contract
    API_DTO_FIELD_REQUIRE(String, content, ZH_WORDS_GETTER("mine.field.content"), true);
    API_DTO_FIELD(List<String>, imageUrlList, ZH_WORDS_GETTER("mine.field.imageUrlList"),
        false, oatpp::List<oatpp::String>::createShared());
public:
    // Validate the request body, an empty string means valid.
    std::string validate() const
    {
        if (!content)
            return "content is required.";
        auto utf8Length = [](const String& value) {
            size_t count = 0;
            for (size_t i = 0; i < value->size(); ++i)
            {
                if ((static_cast<unsigned char>(value->at(i)) & 0xC0) != 0x80)
                    ++count;
            }
            return count;
        };
        if (content->find_first_not_of(" \t\r\n") == std::string::npos)
            return "content is required.";
        if (utf8Length(content) > 500)
            return "content must not exceed 500 characters.";
        if (imageUrlList)
        {
            size_t totalLength = 0;
            for (const auto& item : *imageUrlList)
            {
                if (!item || item->find_first_not_of(" \t\r\n") == std::string::npos)
                    return "imageUrlList contains an empty file key.";
                if (item->size() > 200)
                    return "each imageUrlList file key must not exceed 200 characters.";
                totalLength += utf8Length(item) + 1;
            }
            if (totalLength > 501)
                return "imageUrlList must not exceed 500 characters in total.";
        }
        return "";
    }

};

#include OATPP_CODEGEN_END(DTO)

#endif // !TMS_C5_COMMON_MINE_FEEDBACK_ADD_DTO_H
