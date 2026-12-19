#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#ifndef _WAYBILL_COST_SERVICE_H_
#define _WAYBILL_COST_SERVICE_H_

#include <cstdint>

#include "domain/dto/waybill/WaybillCostSummaryDTO.h"
#include "domain/dto/waybill/WaybillCostUpdateDTO.h"
#include "domain/dto/waybill/WaybillCostResultDTO.h"

/**
 * Business logic of the waybill payable and receivable cost items.
 */
class WaybillCostService
{
public:
	// Query the cost summary of one waybill
	WaybillCostSummaryDTO::Wrapper queryCost(uint64_t waybillId, int64_t enterpriseId);

	// Modify the cost amounts of one waybill and refresh its summary
	WaybillCostResultDTO::Wrapper modifyCosts(const WaybillCostUpdateDTO::Wrapper& dto,
		int64_t enterpriseId);
};

#endif // !_WAYBILL_COST_SERVICE_H_
