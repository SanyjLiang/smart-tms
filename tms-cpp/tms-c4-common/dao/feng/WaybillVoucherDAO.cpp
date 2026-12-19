#include "stdafx.h"
#include "WaybillVoucherDAO.h"
#include "WaybillVoucherMapper.h"
#include "../../domain/do/feng/WaybillVoucherLoadDO.h"
#include "../../domain/do/feng/WaybillDOLoad.h"

std::list<PtrWaybillVoucherDO> WaybillVoucherDAO::selectListByWaybillId(oatpp::Int64 waybillId) {
    SqlParams params;
    std::string sql = R"(
        SELECT 
            v.waybill_id,
            v.type, 
            v.create_time,
            CASE v.type WHEN 1 THEN w.load_pound_list_quantity WHEN 2 THEN w.unload_pound_list_quantity END AS pound_quantity,
            v.attachment, 
            v.scene_attachment
        FROM t_waybill_voucher v
        LEFT JOIN t_waybill w ON v.waybill_id = w.waybill_id
        WHERE v.waybill_id = ?
        LIMIT 1
    )";
    SQLPARAMS_PUSH(params, "d", oatpp::Int64, waybillId);
    return sqlSession->executeQuery<PtrWaybillVoucherDO>(sql, WaybillVoucherLiteMapper(), params);
}

VoucherAndWaybillResult WaybillVoucherDAO::selectDetailByWaybillId(oatpp::Int64 waybillId) {
    VoucherAndWaybillResult res{};
    SqlParams paramsVoucher;
    std::string sqlVoucher = R"(
        SELECT waybill_id, type, attachment, scene_attachment, pound_list_attachment, location, longitude, latitude, create_time
        FROM t_waybill_voucher
        WHERE waybill_id = ?
        LIMIT 1
    )";
    SQLPARAMS_PUSH(paramsVoucher, "d", oatpp::Int64, waybillId);
    res.voucher = sqlSession->executeQueryOne<PtrWaybillVoucherDO>(sqlVoucher, WaybillVoucherMapper(), paramsVoucher);

    SqlParams paramsWaybill;
    std::string sqlWaybill = R"(
        SELECT waybill_id, load_pound_list_quantity, unload_pound_list_quantity, load_time, unload_time
        FROM t_waybill
        WHERE waybill_id = ?
        LIMIT 1
    )";
    SQLPARAMS_PUSH(paramsWaybill, "d", oatpp::Int64, waybillId);
    res.waybill = sqlSession->executeQueryOne<PtrWaybillDO>(sqlWaybill, WaybillMapper(), paramsWaybill);
    return res;
}

bool WaybillVoucherDAO::insert(const WaybillVoucherDO& voucherDO) {
    SqlParams params;
    std::string sql = R"(
        INSERT INTO t_waybill_voucher(
            waybill_id, type, attachment, scene_attachment, pound_list_attachment,
            location, longitude, latitude
        ) VALUES (?,?,?,?,?,?,?,?)
    )";
    SQLPARAMS_PUSH(params, "d", oatpp::Int64 ,voucherDO.getWaybillId());
    SQLPARAMS_PUSH(params, "d", oatpp::Int32, voucherDO.getType());
    SQLPARAMS_PUSH(params, "s", std::string, voucherDO.getAttachment());
    SQLPARAMS_PUSH(params, "s", std::string, voucherDO.getSceneAttachment());
    SQLPARAMS_PUSH(params, "s", std::string, voucherDO.getPoundListAttachment());
    SQLPARAMS_PUSH(params, "s", std::string, voucherDO.getLocation());
    SQLPARAMS_PUSH(params, "d", double, voucherDO.getLongitude());
    SQLPARAMS_PUSH(params, "d", double, voucherDO.getLatitude());

    return sqlSession->executeUpdate(sql, params) > 0;
}

bool WaybillVoucherDAO::updateWaybillPoundByType(oatpp::Int64 waybillId, int type, double poundQuantity, const std::string& timeValue) {
    SqlParams params;
    std::string sql;
    if (type == 1)
    {
        sql = R"(UPDATE t_waybill SET load_pound_list_quantity = ?, load_time = ? WHERE waybill_id = ?)";
    }
    else if (type == 2)
    {
        sql = R"(UPDATE t_waybill SET unload_pound_list_quantity = ?, unload_time = ? WHERE waybill_id = ?)";
    }
    else
    {
        return false;
    }
    SQLPARAMS_PUSH(params, "d", double, poundQuantity);
    SQLPARAMS_PUSH(params, "s", std::string, timeValue);
    SQLPARAMS_PUSH(params, "d", oatpp::Int64, waybillId);
    return sqlSession->executeUpdate(sql, params) > 0;
}
