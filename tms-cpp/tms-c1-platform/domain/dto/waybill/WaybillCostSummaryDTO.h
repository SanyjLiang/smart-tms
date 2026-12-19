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
#ifndef _WAYBILL_COST_SUMMARY_DTO_
#define _WAYBILL_COST_SUMMARY_DTO_

#include "domain/GlobalInclude.h"
#include "domain/dto/waybill/WaybillCostDTO.h"
#include "domain/dto/waybill/WaybillReceiveCostDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Cost summary and cost items of one waybill.
 */
class WaybillCostSummaryDTO : public oatpp::DTO
{
    DTO_INIT(WaybillCostSummaryDTO, DTO);

    API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
    API_DTO_FIELD_DEFAULT(Float64, receiveAmount, ZH_WORDS_GETTER("waybill.field.receiveAmount"));
    API_DTO_FIELD_DEFAULT(Float64, payableAmount, ZH_WORDS_GETTER("waybill.field.payableAmount"));
    API_DTO_FIELD_DEFAULT(Float64, paidAmount, ZH_WORDS_GETTER("waybill.field.paidAmount"));
    API_DTO_FIELD_DEFAULT(Float64, profitAmount, ZH_WORDS_GETTER("waybill.field.profitAmount"));
    API_DTO_FIELD_DEFAULT(List<WaybillCostDTO::Wrapper>, costList, ZH_WORDS_GETTER("waybill.field.costList"));
    API_DTO_FIELD_DEFAULT(
        List<WaybillReceiveCostDTO::Wrapper>,
        receiveCostList,
        ZH_WORDS_GETTER("waybill.field.receiveCostList"));

public:
    WaybillCostSummaryDTO()
    {
        waybillId = 10001;
        receiveAmount = 12800.0;
        payableAmount = 9600.0;
        paidAmount = 2600.0;
        profitAmount = 3200.0;
        costList = {};
        costList->push_back(WaybillCostDTO::createShared());
        receiveCostList = {};
        receiveCostList->push_back(WaybillReceiveCostDTO::createShared());
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_COST_SUMMARY_DTO_
