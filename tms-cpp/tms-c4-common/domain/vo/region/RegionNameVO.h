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
#ifndef _REGION_NAME_VO_H_
#define _REGION_NAME_VO_H_

#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/region/RegionNameDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class RegionNameListJsonVO : public JsonVO<oatpp::List<RegionNameDTO::Wrapper>>
{
    DTO_INIT(RegionNameListJsonVO, JsonVO<oatpp::List<RegionNameDTO::Wrapper>>);

public:
    RegionNameListJsonVO()
    {
        this->data = {};
    }

    void addData(const RegionNameDTO::Wrapper& region)
    {
        this->data->push_back(region);
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_REGION_NAME_VO_H_