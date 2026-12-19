#include "stdafx.h"
#include "WaybillVoucherDAO.h"
#include "WaybillVoucherMapper.h"

namespace {
    const std::string WAYBILL_SELECT =
        "SELECT waybill_id, waybill_number, waybill_status, enterprise_id, driver_id, load_time, unload_time,"
        "load_pound_list_quantity, unload_pound_list_quantity FROM t_waybill ";

    class WaybillLoadUnloadMapper : public Mapper<PtrWaybillDO>
    {
    public:
        PtrWaybillDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<WaybillDO>();
            data->setWaybillId(rs->getInt64("waybill_id"));
            data->setWaybillNumber(rs->getString("waybill_number").asStdString());
            data->setWaybillStatus(rs->getInt("waybill_status"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setDriverId(rs->getInt64("driver_id"));

            if (!rs->isNull("load_pound_list_quantity")) {
                data->setLoadPoundListQuantity(
                    rs->getString("load_pound_list_quantity").asStdString());
            }
            if (!rs->isNull("unload_pound_list_quantity")) {
                data->setUnloadPoundListQuantity(
                    rs->getString("unload_pound_list_quantity").asStdString());
            }

            data->setLoadTime(rs->getString("load_time").asStdString());

            if (!rs->isNull("unload_time")) {
                data->setUnloadTime(rs->getString("unload_time").asStdString());
            }
            return data;
        }
    };
}

PtrWaybillDO WaybillVoucherDAO::lockWaybillById(std::int64_t waybillId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, waybillId);

    return sqlSession->executeQueryOne<PtrWaybillDO>(
        WAYBILL_SELECT + "WHERE waybill_id = ? FOR UPDATE",
        WaybillLoadUnloadMapper(), params);
}

PtrWaybillDO WaybillVoucherDAO::lockWaybillByVoucherId(std::int64_t voucherId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, voucherId);

    return sqlSession->executeQueryOne<PtrWaybillDO>(
        WAYBILL_SELECT + "WHERE waybill_id = "
        "(SELECT waybill_id FROM t_waybill_voucher WHERE waybill_voucher_id = ?) "
        "FOR UPDATE",
        WaybillLoadUnloadMapper(), params);
}

PtrWaybillVoucherDO WaybillVoucherDAO::selectById(std::int64_t voucherId)
{
    const std::string sql =
        "SELECT waybill_voucher_id, waybill_id, type, attachment, scene_attachment, "
        "pound_list_attachment, location, latitude, longitude, create_time "
        "FROM t_waybill_voucher WHERE waybill_voucher_id = ? FOR UPDATE";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, voucherId);

    return sqlSession->executeQueryOne<PtrWaybillVoucherDO>(
        sql, PtrWaybillVoucherMapper(), params);
}

bool WaybillVoucherDAO::exists(std::int64_t waybillId, std::int32_t type)
{
    const std::string sql =
        "SELECT COUNT(*) FROM t_waybill_voucher WHERE waybill_id = ? AND type = ?";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", std::int64_t, waybillId);
    SQLPARAMS_PUSH(params, "i", std::int32_t, type);

    return sqlSession->executeQueryNumerical(sql, params) > 0;
}