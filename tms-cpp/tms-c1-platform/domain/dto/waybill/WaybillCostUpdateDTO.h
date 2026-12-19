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
#ifndef _WAYBILL_COST_UPDATE_DTO_
#define _WAYBILL_COST_UPDATE_DTO_

#include "domain/GlobalInclude.h"
#include "domain/dto/waybill/WaybillCostItemUpdateDTO.h"
#include "domain/dto/waybill/WaybillReceiveCostItemUpdateDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body used to modify payable and receivable waybill costs.
 */
class WaybillCostUpdateDTO : public oatpp::DTO
{
    DTO_INIT(WaybillCostUpdateDTO, DTO);

    API_DTO_FIELD_REQUIRE(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"), true);
    API_DTO_FIELD_DEFAULT(
        List<WaybillCostItemUpdateDTO::Wrapper>,
        costItemList,
        ZH_WORDS_GETTER("waybill.field.costItemList"));
    API_DTO_FIELD_DEFAULT(
        List<WaybillReceiveCostItemUpdateDTO::Wrapper>,
        receiveCostItemList,
        ZH_WORDS_GETTER("waybill.field.receiveCostItemList"));

public:
    WaybillCostUpdateDTO()
    {
        waybillId = 10001;
        costItemList = {};
        costItemList->push_back(WaybillCostItemUpdateDTO::createShared());
        receiveCostItemList = {};
        receiveCostItemList->push_back(WaybillReceiveCostItemUpdateDTO::createShared());
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_COST_UPDATE_DTO_
