#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/24 19:50:00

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
#ifndef _WAYBILL_COST_DO_
#define _WAYBILL_COST_DO_

#include <cstdint>
#include "DoInclude.h"

/**
 * Waybill cost database entity, mapped from table t_waybill_cost.
 */
class WaybillCostDO : public BaseDO
{
	// Primary key (bigint)
	MYSQL_SYNTHESIZE(uint64_t, waybillCostId, WaybillCostId);
	// Waybill id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Cost item id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, costItemId, CostItemId);
	// Cost item type (tinyint)
	MYSQL_SYNTHESIZE(int, costItemType, CostItemType);
	// Cost item category (tinyint)
	MYSQL_SYNTHESIZE(int, costItemCategory, CostItemCategory);
	// Cost item name (varchar 200)
	MYSQL_SYNTHESIZE(string, costItemName, CostItemName);
	// Cost amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, costAmount, CostAmount);
	// Paid cost amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, paidCostAmount, PaidCostAmount);
	// Remark (varchar 1000)
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Create time (datetime)
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time (datetime)
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	WaybillCostDO() : BaseDO("t_waybill_cost")
	{
		MYSQL_ADD_FIELD_PK("waybill_cost_id", "ull", waybillCostId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_id", "ull", costItemId, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_type", "i", costItemType, false);
		MYSQL_ADD_FIELD("cost_item_category", "i", costItemCategory);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_name", "s", costItemName, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_amount", "d", costAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("paid_cost_amount", "d", paidCostAmount, false);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

// Smart pointer alias of the waybill cost entity
typedef std::shared_ptr<WaybillCostDO> PtrWaybillCostDO;

#endif // !_WAYBILL_COST_DO_
