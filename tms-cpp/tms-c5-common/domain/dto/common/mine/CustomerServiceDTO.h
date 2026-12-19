#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#ifndef _CUSTOMERSERVICE_DTO_
#define _CUSTOMERSERVICE_DTO_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Customer service message.
class CustomerServiceQuestionDTO : public oatpp::DTO
{
    DTO_INIT(CustomerServiceQuestionDTO, DTO);
    API_DTO_FIELD_REQUIRE(String, content, ZH_WORDS_GETTER("customerService.field.content"), true);
public:
    std::string validate() const
    {
        if (!content || content->find_first_not_of(" \t\r\n\f\v") == std::string::npos)
            return "contact content is required";
        if (content->size() > 500)
            return "contact content exceeds 500 characters";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CUSTOMERSERVICE_DTO_
