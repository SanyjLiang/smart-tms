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
#ifndef _WAYBILL_COST_DTO_
#define _WAYBILL_COST_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Payable cost item attached to a waybill.
 */
class WaybillCostDTO : public oatpp::DTO
{
    DTO_INIT(WaybillCostDTO, DTO);

    API_DTO_FIELD_DEFAULT(UInt64, waybillCostId, ZH_WORDS_GETTER("waybill.field.waybillCostId"));
    API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
    API_DTO_FIELD_DEFAULT(UInt64, costItemId, ZH_WORDS_GETTER("waybill.field.costItemId"));
    API_DTO_FIELD_DEFAULT(Int32, costItemType, ZH_WORDS_GETTER("waybill.field.costItemType"));
    API_DTO_FIELD_DEFAULT(Int32, costItemCategory, ZH_WORDS_GETTER("waybill.field.costItemCategory"));
    API_DTO_FIELD_DEFAULT(String, costItemName, ZH_WORDS_GETTER("waybill.field.costItemName"));
    API_DTO_FIELD_DEFAULT(Float64, costAmount, ZH_WORDS_GETTER("waybill.field.costAmount"));
    API_DTO_FIELD_DEFAULT(Float64, paidCostAmount, ZH_WORDS_GETTER("waybill.field.paidCostAmount"));
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("waybill.field.remark"));
    API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("waybill.field.createTime"));
    API_DTO_FIELD_DEFAULT(String, updateTime, ZH_WORDS_GETTER("waybill.field.updateTime"));

public:
    WaybillCostDTO()
    {
        waybillCostId = 70001;
        waybillId = 10001;
        costItemId = 80001;
        costItemType = 1;
        costItemCategory = 1;
        costItemName = "Freight";
        costAmount = 3200.0;
        paidCostAmount = 1200.0;
        remark = "Sample payable cost";
        createTime = "2026-11-17 10:10:00";
        updateTime = "2026-11-18 16:00:00";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_COST_DTO_
