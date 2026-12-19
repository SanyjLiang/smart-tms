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
#ifndef _WAYBILL_COST_DAO_H_
#define _WAYBILL_COST_DAO_H_

#include "BaseDAO.h"
#include "domain/do/waybill/WaybillCostDO.h"
#include "domain/do/waybill/WaybillReceiveCostDO.h"

#include <cstdint>
#include <list>
#include <string>

/**
 * Data access of the waybill payable and receivable cost items.
 */
class WaybillCostDAO : public BaseDAO
{
public:
	// Select the payable cost items of one waybill
	std::list<PtrWaybillCostDO> selectCosts(uint64_t waybillId);

	// Select the receivable cost items of one waybill
	std::list<PtrWaybillReceiveCostDO> selectReceiveCosts(uint64_t waybillId);

	// Check that the waybill belongs to the enterprise
	bool existsWaybill(uint64_t waybillId, int64_t enterpriseId);

	// Update the amount and the remark of one payable cost item
	int updateCostItem(uint64_t waybillId, uint64_t waybillCostId, double costAmount,
		const std::string& remark, const std::string& updateTime);

	// Update the amount and the remark of one receivable cost item
	int updateReceiveCostItem(uint64_t waybillId, uint64_t waybillReceiveCostId,
		double costAmount, const std::string& remark, const std::string& updateTime);

	// Refresh the amount summary of the waybill
	int updateWaybillTotals(uint64_t waybillId, double payableAmount, double receiveAmount,
		double profitAmount, const std::string& updateTime);
};

#endif // !_WAYBILL_COST_DAO_H_
