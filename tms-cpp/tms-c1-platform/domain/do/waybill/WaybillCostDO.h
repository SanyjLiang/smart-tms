#pragma once
#ifndef _WAYBILL_COST_DO_
#define _WAYBILL_COST_DO_
#include "../DoInclude.h"
#include <cstdint>

/**
 *运单-应付费用（表t_waybill_cost）
 */
class WaybillCostDO : public BaseDO
{
	//表t_waybill_cost主键
	MYSQL_SYNTHESIZE(int64_t, waybillCostId, WaybillCostId);
	//运单id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	//费用项id
	MYSQL_SYNTHESIZE(int64_t, costItemId, CostItemId);
	//费用项类型
	MYSQL_SYNTHESIZE(int, costItemType, CostItemType);
	//费用项分类
	MYSQL_SYNTHESIZE(int, costItemCategory, CostItemCategory);
	//费用项名称
	MYSQL_SYNTHESIZE(string, costItemName, CostItemName);
	//费用
	MYSQL_SYNTHESIZE(double, costAmount, CostAmount);
	// 已支付金额
	MYSQL_SYNTHESIZE(double, paidCostAmount, PaidCostAmount);
	//备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	//创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	//更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	WaybillCostDO() : BaseDO("t_waybill_cost")
	{
		MYSQL_ADD_FIELD_PK("waybill_cost_id", "ll", waybillCostId);
		MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD("cost_item_id", "ll", costItemId);
		MYSQL_ADD_FIELD("cost_item_type", "i", costItemType);
		MYSQL_ADD_FIELD_NULLABLE("cost_item_category", "i", costItemCategory, true);
		MYSQL_ADD_FIELD("cost_item_name", "s", costItemName);
		MYSQL_ADD_FIELD("cost_amount", "d", costAmount);
		MYSQL_ADD_FIELD("paid_cost_amount", "d", paidCostAmount);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
	}
};

typedef std::shared_ptr<WaybillCostDO> PtrWaybillCostDO;
#endif // !_WAYBILL_COST_DO_


