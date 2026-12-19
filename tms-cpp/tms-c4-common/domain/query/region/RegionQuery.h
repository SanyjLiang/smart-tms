#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18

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
#ifndef _REGION_QUERY_H_
#define _REGION_QUERY_H_

#include "../../GlobalInclude.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class RegionQuery : public oatpp::DTO
{
    DTO_INIT(RegionQuery, DTO);

    DTO_FIELD(String, areaName);
    DTO_FIELD(String, parentCode) = "0";
    DTO_FIELD_INFO(parentCode) {
        info->required = false;
        info->description = ZH_WORDS_GETTER("region.field.parentId");
    }

public:
    std::string validate()
    {
        if (!parentCode || parentCode->empty())
            return "parentCode invalidate.";
        unsigned long long value = 0;
        for (char ch : *parentCode)
        {
            if (ch < '0' || ch > '9')
                return "parentCode invalidate.";
            value = value * 10 + static_cast<unsigned long long>(ch - '0');
            if (value > 4294967295ULL)
                return "parentCode invalidate.";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_REGION_QUERY_H_
