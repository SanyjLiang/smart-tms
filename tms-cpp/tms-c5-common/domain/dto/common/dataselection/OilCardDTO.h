#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: serendipity
 @Date: 2026/11/20 22:20:00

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
#ifndef _OIL_CARD_DTO_
#define _OIL_CARD_DTO_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Columns follow t_oil_card. The list label is oil_card_no plus type text, not a separate field.
class OilCardDTO : public oatpp::DTO
{
    DTO_INIT(OilCardDTO, DTO);
    DTO_FIELD(Int64, oilCardId);
    DTO_FIELD_INFO(oilCardId) {
        info->description = ZH_WORDS_GETTER("oil_card.field.oil_card_id");
        info->required = true;
    }
    DTO_FIELD(String, oilCardNo);
    DTO_FIELD_INFO(oilCardNo) {
        info->description = ZH_WORDS_GETTER("oil_card.field.oil_card_no");
        info->required = true;
    }
    DTO_FIELD(Int32, type);
    DTO_FIELD_INFO(type) {
        info->description = ZH_WORDS_GETTER("oil_card.field.type");
        info->required = true;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_OIL_CARD_DTO_
