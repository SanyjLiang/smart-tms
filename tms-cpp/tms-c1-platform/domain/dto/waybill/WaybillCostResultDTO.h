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
#ifndef _WAYBILL_COST_RESULT_DTO_
#define _WAYBILL_COST_RESULT_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Result returned after updating waybill costs.
 */
class WaybillCostResultDTO : public oatpp::DTO
{
    DTO_INIT(WaybillCostResultDTO, DTO);

    API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
    API_DTO_FIELD_DEFAULT(Float64, payableAmount, ZH_WORDS_GETTER("waybill.field.payableAmount"));
    API_DTO_FIELD_DEFAULT(Float64, receiveAmount, ZH_WORDS_GETTER("waybill.field.receiveAmount"));
    API_DTO_FIELD_DEFAULT(Float64, profitAmount, ZH_WORDS_GETTER("waybill.field.profitAmount"));
    API_DTO_FIELD_DEFAULT(String, message, ZH_WORDS_GETTER("waybill.field.message"));

public:
    WaybillCostResultDTO()
    {
        waybillId = 10001;
        payableAmount = 9600.0;
        receiveAmount = 12800.0;
        profitAmount = 3200.0;
        message = "Cost modification example";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_COST_RESULT_DTO_
