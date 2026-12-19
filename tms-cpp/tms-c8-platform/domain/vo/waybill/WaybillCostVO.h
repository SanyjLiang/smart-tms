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
#ifndef _WAYBILL_COST_VO_
#define _WAYBILL_COST_VO_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/WaybillCostSummaryDTO.h"
#include "domain/dto/waybill/WaybillCostResultDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * JSON response containing one waybill cost summary.
 */
class WaybillCostSummaryJsonVO : public JsonVO<WaybillCostSummaryDTO::Wrapper>
{
    DTO_INIT(WaybillCostSummaryJsonVO, JsonVO<WaybillCostSummaryDTO::Wrapper>);
};

/**
 * JSON response returned after modifying waybill costs.
 */
class WaybillCostResultJsonVO : public JsonVO<WaybillCostResultDTO::Wrapper>
{
    DTO_INIT(WaybillCostResultJsonVO, JsonVO<WaybillCostResultDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_COST_VO_
