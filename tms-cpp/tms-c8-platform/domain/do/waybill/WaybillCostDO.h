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
#ifndef _WAYBILL_COST_DO_H_
#define _WAYBILL_COST_DO_H_

#include "../DoInclude.h"

/**
 * Payable cost item of one waybill, maps to table t_waybill_cost.
 */
class WaybillCostDO : public BaseDO
{
	// Waybill cost ID
	MYSQL_SYNTHESIZE(uint64_t, waybillCostId, WaybillCostId);
	// Waybill ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Cost item ID
	MYSQL_SYNTHESIZE(uint64_t, costItemId, CostItemId);
	// Cost item type
	MYSQL_SYNTHESIZE(int, costItemType, CostItemType);
	// Cost item category
	MYSQL_SYNTHESIZE(int, costItemCategory, CostItemCategory);
	// Cost item name
	MYSQL_SYNTHESIZE(string, costItemName, CostItemName);
	// Cost amount
	MYSQL_SYNTHESIZE(double, costAmount, CostAmount);
	// Paid cost amount
	MYSQL_SYNTHESIZE(double, paidCostAmount, PaidCostAmount);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	WaybillCostDO() : BaseDO("t_waybill_cost")
	{
		MYSQL_ADD_FIELD_PK("waybill_cost_id", "ull", waybillCostId);
		MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("cost_item_id", "ull", costItemId);
		MYSQL_ADD_FIELD("cost_item_type", "i", costItemType);
		MYSQL_ADD_FIELD("cost_item_category", "i", costItemCategory);
		MYSQL_ADD_FIELD("cost_item_name", "s", costItemName);
		MYSQL_ADD_FIELD("cost_amount", "d", costAmount);
		MYSQL_ADD_FIELD_NULLABLE("paid_cost_amount", "d", paidCostAmount, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, true);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<WaybillCostDO> PtrWaybillCostDO;

#endif // !_WAYBILL_COST_DO_H_
