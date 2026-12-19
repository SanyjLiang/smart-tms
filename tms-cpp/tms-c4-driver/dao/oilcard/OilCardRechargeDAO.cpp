#include "stdafx.h"
#include "OilCardRechargeDAO.h"
#include "OilCardRechargeMapper.h"

PtrWaybillOilCardRechargeApplyDO
OilCardRechargeDAO::selectById(std::int64_t id)
{
    std::string sql =
        "SELECT "
        "recharge_apply_id, recharge_apply_no, order_type, "
        "enterprise_id, oil_card_id, oil_card_no, "
        "waybill_id, driver_id, vehicle_id, amount, "
        "remark, audit_status, create_user_id, "
        "create_time, update_time "
        "FROM t_waybill_oil_card_recharge_apply "
        "WHERE recharge_apply_id = ?";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, id);

    return sqlSession->executeQueryOne<PtrWaybillOilCardRechargeApplyDO>(
        sql,
        OilCardRechargeMapper(),
        params
    );
}
