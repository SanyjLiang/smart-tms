#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouyiyekaixin
 @Date: 2026/11/19 10:00:00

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
#ifndef _WAYBILL_COST_ITEM_UPDATE_DTO_
#define _WAYBILL_COST_ITEM_UPDATE_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Editable payable cost item.
 */
class WaybillCostItemUpdateDTO : public oatpp::DTO
{
    DTO_INIT(WaybillCostItemUpdateDTO, DTO);

    API_DTO_FIELD_REQUIRE(UInt64, waybillCostId, ZH_WORDS_GETTER("waybill.field.waybillCostId"), true);
    API_DTO_FIELD_REQUIRE(Float64, costAmount, ZH_WORDS_GETTER("waybill.field.costAmount"), true);
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("waybill.field.remark"));

public:
    WaybillCostItemUpdateDTO()
    {
        waybillCostId = 70001;
        costAmount = 3500.0;
        remark = "Updated payable cost";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_COST_ITEM_UPDATE_DTO_
