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
#ifndef _AREANAMEDTO_H_
#define _AREANAMEDTO_H_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
class AreaNameDTO : public oatpp::DTO {
    DTO_INIT(AreaNameDTO, DTO);
    DTO_FIELD(String, areaCode);
    DTO_FIELD_INFO(areaCode) {
        info->description = ZH_WORDS_GETTER("data-selection.field.area-code");
        info->required = true;
    }
    DTO_FIELD(String, areaName);
    DTO_FIELD_INFO(areaName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.area-name");
        info->required = true;
    }
    API_DTO_FIELD(Int32, subCount, ZH_WORDS_GETTER("data-selection.field.sub-count"), true, 0);
};
#include OATPP_CODEGEN_END(DTO)
#endif
