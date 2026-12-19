#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Oil card picker item model, aligned with the C8 contract
class OilCardDTO : public oatpp::DTO {
    DTO_INIT(OilCardDTO, DTO);

    // Oil card ID
    DTO_FIELD(UInt64, oilCardId);
    DTO_FIELD_INFO(oilCardId) { info->description = ZH_WORDS_GETTER("oil.field.oil-card-id"); }

    // Oil card number
    DTO_FIELD(String, oilCardNo);
    DTO_FIELD_INFO(oilCardNo) { info->description = ZH_WORDS_GETTER("oil.field.oil-card-no"); }
};

#include OATPP_CODEGEN_END(DTO)
