#include "stdafx.h"
#include "WaybillCostDAO.h"
#include "WaybillCostMapper.h"

std::list<PtrWaybillCostDO>
WaybillCostDAO::selectByWaybillId(std::int64_t waybillId)
{
    std::string sql =
        "SELECT "
        "waybill_cost_id, waybill_id, cost_item_id, "
        "cost_item_type, cost_item_category, cost_item_name, "
        "cost_amount, paid_cost_amount, remark, "
        "create_time, update_time "
        "FROM t_waybill_cost "
        "WHERE waybill_id = ? "
        "ORDER BY create_time DESC";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, waybillId);

    return sqlSession->executeQuery<PtrWaybillCostDO>(
        sql,
        WaybillCostMapper(),
        params
    );
}
