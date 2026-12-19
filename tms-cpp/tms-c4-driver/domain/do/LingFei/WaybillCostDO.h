#pragma once
#ifndef C4_DRIVER_WAYBILL_COST_DO_H
#define C4_DRIVER_WAYBILL_COST_DO_H

#include "../DoInclude.h"
#include <cstdint>

class WaybillCostDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, waybillCostId, WaybillCostId);
    MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::int64_t, costItemId, CostItemId);
    MYSQL_SYNTHESIZE(int, costItemType, CostItemType);
    MYSQL_SYNTHESIZE(int, costItemCategory, CostItemCategory);
    MYSQL_SYNTHESIZE(std::string, costItemName, CostItemName);
    MYSQL_SYNTHESIZE(double, costAmount, CostAmount);
    MYSQL_SYNTHESIZE(double, paidCostAmount, PaidCostAmount);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    WaybillCostDO()
        : BaseDO("t_waybill_cost")
    {
        MYSQL_ADD_FIELD_PK("waybill_cost_id", "ll", waybillCostId);
        MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, false);
        MYSQL_ADD_FIELD_NULLABLE("cost_item_id", "ll", costItemId, false);
        MYSQL_ADD_FIELD_NULLABLE("cost_item_type", "i", costItemType, false);
        MYSQL_ADD_FIELD_NULLABLE("cost_item_category", "i", costItemCategory, true);
        MYSQL_ADD_FIELD_NULLABLE("cost_item_name", "s", costItemName, false);
        MYSQL_ADD_FIELD_NULLABLE("cost_amount", "d", costAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("paid_cost_amount", "d", paidCostAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }

    WaybillCostDO(WaybillCostDO&&) = delete;
    WaybillCostDO& operator=(WaybillCostDO&&) = delete;
};

using PtrWaybillCostDO = std::shared_ptr<WaybillCostDO>;

#endif // C4_DRIVER_WAYBILL_COST_DO_H
