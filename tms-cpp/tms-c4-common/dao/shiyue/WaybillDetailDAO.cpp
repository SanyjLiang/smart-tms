#include "stdafx.h"
#include "WaybillDetailDAO.h"
#include "WaybillDetailMapper.h"

WaybillSummaryDTO::Wrapper WaybillDetailDAO::selectByWaybillId(std::uint64_t waybillId)
{
    const char* sql = "SELECT w.waybill_id, w.waybill_number, w.waybill_status, w.route_name, "
        "w.lead_seal_number, d.driver_name, v.vehicle_number FROM t_waybill w "
        "LEFT JOIN t_driver d ON d.driver_id = w.driver_id "
        "LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id WHERE w.waybill_id = ?";
    std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(sql));
    stmt->setUInt64(1, waybillId);
    std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
    if (!rows->next()) return nullptr;
    auto data = WaybillSummaryDTO::createShared();
    data->waybillId = rows->getUInt64("waybill_id");
    data->waybillNumber = rows->getString("waybill_number").asStdString();
    data->waybillStatus = rows->getInt("waybill_status");
    data->routeName = rows->getString("route_name").asStdString();
    data->leadSealNumber = rows->getString("lead_seal_number").asStdString();
    data->driverName = rows->getString("driver_name").asStdString();
    data->vehicleNumber = rows->getString("vehicle_number").asStdString();
    return data;
}

std::list<PtrWaybillGoodsDO> WaybillDetailDAO::selectGoodsByWaybillId(std::int64_t waybillId)
{
    const std::string sql =
        "SELECT waybill_goods_id, waybill_id, order_id, order_goods_id, "
        "goods_type, goods_name, goods_quantity, goods_unit, remark, "
        "create_time, update_time "
        "FROM t_waybill_goods "
        "WHERE waybill_id = ? "
        "ORDER BY waybill_goods_id";

    return sqlSession->executeQuery<PtrWaybillGoodsDO>(
        sql,
        WaybillGoodsMapper(),
        "%ll",
        waybillId
    );
}

std::list<PtrWaybillPathDO> WaybillDetailDAO::selectPathsByWaybillId(std::int64_t waybillId)
{
    const std::string sql =
        "SELECT waybill_path_id, waybill_id, type, province, province_name, "
        "city, city_name, district, district_name, address, contact_name, "
        "contact_phone, longitude, latitude, update_time, create_time "
        "FROM t_waybill_path "
        "WHERE waybill_id = ? "
        "ORDER BY type, waybill_path_id";

    return sqlSession->executeQuery<PtrWaybillPathDO>(
        sql,
        WaybillPathMapper(),
        "%s",
        std::to_string(waybillId)
    );
}
