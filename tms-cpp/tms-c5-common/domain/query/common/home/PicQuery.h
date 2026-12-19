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
#ifndef PIC_QUERY_H
#define PIC_QUERY_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Query object of the mobile home carousel list.
class PicQuery : public oatpp::DTO
{
    DTO_INIT(PicQuery, DTO);
    API_DTO_FIELD(Int32, type, ZH_WORDS_GETTER("pic.field.type"), false, 1);
public:
    std::string validate() const
    {
        if (!type || type.getValue(0) <= 0)
            return "type must be a positive integer";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // PIC_QUERY_H
