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
#ifndef PROFILE_CUSTOMER_SERVICEDTO_H
#define PROFILE_CUSTOMER_SERVICEDTO_H

#include "../../GlobalInclude.h"

#include <algorithm>
#include <cctype>
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

class CustomerServiceDTO : public oatpp::DTO
{
    DTO_INIT(CustomerServiceDTO, DTO);

    // 联系客服留言内容
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = ZH_WORDS_GETTER("profile.field.contact-content");
        info->required = true;
    }

    std::string validate() const
    {
        const std::string contentText = content ? content.getValue("") : "";
        if (contentText.empty() || std::all_of(contentText.begin(), contentText.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "contact content is required";
        }
        const auto charCount = std::count_if(contentText.begin(), contentText.end(),
            [](unsigned char byte) { return (byte & 0xC0) != 0x80; });
        if (charCount > 500 || contentText.size() > 500)
        {
            return "contact content exceeds 500 characters";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // PROFILE_CUSTOMER_SERVICEDTO_H
