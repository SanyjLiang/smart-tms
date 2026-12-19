#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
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
#ifndef _DATA_SELECTION_VO_H_
#define _DATA_SELECTION_VO_H_
#include "domain/dto/dataSelection/DictionaryValueDTO.h"
#include "domain/dto/dataSelection/AreaNameDTO.h"
#include "domain/dto/dataSelection/ShipperNameDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)
class DictionaryValueJsonVO : public JsonVO<oatpp::List<DictionaryValueDTO::Wrapper>> {
    DTO_INIT(DictionaryValueJsonVO, JsonVO<oatpp::List<DictionaryValueDTO::Wrapper>>);
public:
    DictionaryValueJsonVO() {
        data = {};
    }
};
class AreaNameJsonVO : public JsonVO<oatpp::List<AreaNameDTO::Wrapper>> {
    DTO_INIT(AreaNameJsonVO, JsonVO<oatpp::List<AreaNameDTO::Wrapper>>);
public:
    AreaNameJsonVO() {
        data = {};
    }
};
class ShipperNamePageJsonVO : public JsonVO<ShipperNamePageDTO::Wrapper> {
    DTO_INIT(ShipperNamePageJsonVO, JsonVO<ShipperNamePageDTO::Wrapper>);
public:
    ShipperNamePageJsonVO() { data = ShipperNamePageDTO::createShared(); }
};
#include OATPP_CODEGEN_END(DTO)
#endif
