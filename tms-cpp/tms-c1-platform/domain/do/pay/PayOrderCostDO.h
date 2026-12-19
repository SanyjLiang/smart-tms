#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/11/25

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
#ifndef _PAY_ORDER_COST_DO_H_
#define _PAY_ORDER_COST_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * 付款单-费用项 数据对象（t_pay_order_cost）
 */
class PayOrderCostDO : public BaseDO
{
	// 归属信息
	// 主键id
	MYSQL_SYNTHESIZE(int64_t, payOrderCostId, PayOrderCostId);
	// 付款单id
	MYSQL_SYNTHESIZE(int64_t, payOrderId, PayOrderId);
	// 运单id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// 运单费用项id
	MYSQL_SYNTHESIZE(int64_t, waybillCostId, WaybillCostId);

	// 费用项
	// 费用项id
	MYSQL_SYNTHESIZE(int64_t, costItemId, CostItemId);
	// 费用项类型
	MYSQL_SYNTHESIZE(int32_t, costItemType, CostItemType);
	// 费用项分类 1运费 10异常 15油卡 100其他
	MYSQL_SYNTHESIZE(int32_t, costItemCategory, CostItemCategory);
	// 费用项名称
	MYSQL_SYNTHESIZE(string, costItemName, CostItemName);
	// 备注（可空）
	MYSQL_SYNTHESIZE(string, remark, Remark);

	// 金额（decimal 用 string 精确承载，避免 double 精度丢失）
	// 应付金额
	MYSQL_SYNTHESIZE(string, costAmount, CostAmount);

	// 创建与更新
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	PayOrderCostDO() : BaseDO("t_pay_order_cost")
	{
		MYSQL_ADD_FIELD_PK("pay_order_cost_id", "ll", payOrderCostId);
		MYSQL_ADD_FIELD_NULLABLE("pay_order_id", "ll", payOrderId, false);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("waybill_cost_id", "ll", waybillCostId, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_id", "ll", costItemId, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_type", "i", costItemType, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_category", "i", costItemCategory, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_name", "s", costItemName, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("cost_amount", "s", costAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

// 给PayOrderCostDO智能指针设定一个别名方便使用
typedef std::shared_ptr<PayOrderCostDO> PtrPayOrderCostDO;

#endif // !_PAY_ORDER_COST_DO_H_
