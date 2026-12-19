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
#ifndef _SHIPPERNAMEDTO_H_
#define _SHIPPERNAMEDTO_H_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
class ShipperNameDTO : public oatpp::DTO {
    DTO_INIT(ShipperNameDTO, DTO);
    DTO_FIELD(UInt64, shipperId);
    DTO_FIELD_INFO(shipperId) {
        info->description = ZH_WORDS_GETTER("data-selection.field.shipper-id");
        info->required = true;
    }
    DTO_FIELD(String, consignor);
    DTO_FIELD_INFO(consignor) {
        info->description = ZH_WORDS_GETTER("data-selection.field.consignor");
        info->required = true;
    }
};
class ShipperNamePageDTO : public PageDTO<ShipperNameDTO::Wrapper> {
    DTO_INIT(ShipperNamePageDTO, PageDTO<ShipperNameDTO::Wrapper>);
public:
    ShipperNamePageDTO() {
        pageIndex = 1; pageSize = 10; total = v_int64(0); pages = v_int64(0);
        rows = {};
    }
};
#include OATPP_CODEGEN_END(DTO)
#endif
