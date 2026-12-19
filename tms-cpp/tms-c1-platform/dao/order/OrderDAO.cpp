/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/27 22:00:00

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
#include "stdafx.h"
#include "OrderDAO.h"
#include "OrderMapper.h"
#include "domain/do/order/OrderGoodsDO.h"
#include "domain/do/order/OrderPathDO.h"

#include <memory>
#include <stdexcept>
#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

// 获取订单详情+修改订单+分配司机
PtrOrderDO OrderDAO::selectById(int64_t orderId, int64_t enterpriseId) {
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, orderId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	std::string sql = "SELECT order_id,order_no,shipper_id,enterprise_id,order_type,schedule_id,schedule_flag, business_type_code,container_business_type_id,cabinet_id,distance,status,tax_point,single_trip_receive_amount,single_trip_freight_amount,load_time,unload_time,latest_packing_time,area_id,remark,shipper_contact,shipper_order_number,create_user_name,create_time,update_time "
		"FROM t_order "
		"WHERE order_id = ? AND enterprise_id = ? AND deleted_flag = 0";
	return sqlSession->executeQueryOne<PtrOrderDO>(sql, OrderMapper(), params);

}

int OrderDAO::updateByIdAndEnterprise(const OrderDO& data, int64_t orderId, int64_t enterpriseId)
{
	SqlParams params;
	std::ostringstream sql;
	sql << "UPDATE " << data.getTable() << " SET ";
	bool isFirst = true;
	for (auto field : data.getFields())
	{
		if (extractFieldValue(field, &params))
		{
			if (!isFirst) sql << ", ";
			else isFirst = false;
			sql << field->getColumn() << " = ?";
		}
	}
	SQLPARAMS_PUSH(params, "ll", int64_t, orderId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	sql << " WHERE order_id = ? AND enterprise_id = ?";
	return sqlSession->executeUpdate(sql.str(), params);
}

/*
 Copyright Zero One Star. All rights reserved.

 @Author: yanfeng
 @Date: 2026/11/26 15:30:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/#include "stdafx.h"
#include "OrderDAO.h"
#include <sstream>

std::string OrderDAO::sanitizeIds(const std::string& raw)
{
    std::string out;
    char prev = 0;
    for (char ch : raw)
    {
        if (ch >= '0' && ch <= '9') { out.push_back(ch); prev = ch; }
        else if (ch == ',' && !out.empty() && prev != ',') { out.push_back(ch); prev = ch; }
    }
    while (!out.empty() && out.back() == ',') out.pop_back();
    return out;
}

std::string OrderDAO::queryConditionBuilder(const OrderQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
{
    std::stringstream sqlCondition;
    sqlCondition << " WHERE o.deleted_flag = 0 AND o.enterprise_id = ?";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

    if (query->orderKeyword && !query->orderKeyword->empty())
    {
        std::string kw = query->orderKeyword.getValue("");
        sqlCondition << " AND (o.order_no LIKE CONCAT('%',?,'%') OR s.short_name LIKE CONCAT('%',?,'%'))";
        SQLPARAMS_PUSH(params, "s", std::string, kw);
        SQLPARAMS_PUSH(params, "s", std::string, kw);
    }
    if (query->statuses && !query->statuses->empty())
    {
        std::string ids = sanitizeIds(query->statuses.getValue(""));
        if (!ids.empty()) sqlCondition << " AND o.status IN (" << ids << ")";
    }
    if (query->transportTypes && !query->transportTypes->empty())
    {
        std::string ids = sanitizeIds(query->transportTypes.getValue(""));
        if (!ids.empty()) sqlCondition << " AND o.business_type_code IN (" << ids << ")";
    }
    if (query->createdDate && !query->createdDate->empty())
    {
        std::string day = query->createdDate.getValue("");
        sqlCondition << " AND o.create_time >= ? AND o.create_time < DATE_ADD(?, INTERVAL 1 DAY)";
        SQLPARAMS_PUSH(params, "s", std::string, day);
        SQLPARAMS_PUSH(params, "s", std::string, day);
    }
    return sqlCondition.str();
}

uint64_t OrderDAO::count(const OrderQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_order o "
        "LEFT JOIN t_shipper s ON s.shipper_id = o.shipper_id";
    sql += queryConditionBuilder(query, enterpriseId, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrOrderListRow> OrderDAO::selectWithPage(const OrderQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    if (pageIndex == 0) pageIndex = 1;
    if (pageSize == 0) pageSize = 10;

    std::string sql =
        "SELECT o.order_id, o.order_no, o.status, "
        "IFNULL(s.short_name,'') AS shipper_name, "
        "IFNULL(e.actual_name,'') AS schedule_name, "
        "IFNULL(DATE_FORMAT(o.load_time,'%Y-%m-%d %H:%i:%s'),'') AS load_time, "
        "IFNULL(DATE_FORMAT(o.unload_time,'%Y-%m-%d %H:%i:%s'),'') AS unload_time "
        "FROM t_order o "
        "LEFT JOIN t_shipper s ON s.shipper_id = o.shipper_id "
        "LEFT JOIN t_employee e ON e.employee_id = o.schedule_id";
    sql += queryConditionBuilder(query, enterpriseId, params);
    sql += " ORDER BY o.create_time DESC, o.order_id DESC";
    sql += " LIMIT " + std::to_string((pageIndex - 1) * pageSize) + "," + std::to_string(pageSize);
    return sqlSession->executeQuery<PtrOrderListRow>(sql, OrderListRowMapper(), params);
}


std::string OrderDAO::selectShipperName(int64_t shipperId)
{
    if (shipperId <= 0) return "";
    SqlParams params;
    std::string sql = "SELECT IFNULL(short_name,'') FROM t_shipper WHERE shipper_id = ?";
    SQLPARAMS_PUSH(params, "ll", int64_t, shipperId);
    return sqlSession->executeQueryOne<std::string>(sql, OrderStringMapper(), params);
}

std::string OrderDAO::selectEmployeeName(int64_t employeeId)
{
    if (employeeId <= 0) return "";
    SqlParams params;
    std::string sql = "SELECT IFNULL(actual_name,'') FROM t_employee WHERE employee_id = ?";
    SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);
    return sqlSession->executeQueryOne<std::string>(sql, OrderStringMapper(), params);
}

std::string OrderDAO::selectEnterpriseName(int64_t enterpriseId)
{
    if (enterpriseId <= 0) return "";
    SqlParams params;
    std::string sql = "SELECT IFNULL(enterprise_name,'') FROM t_oa_enterprise WHERE enterprise_id = ?";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    return sqlSession->executeQueryOne<std::string>(sql, OrderStringMapper(), params);
}

std::list<PtrOrderGoodsDO> OrderDAO::selectGoods(std::string orderId)
{
    SqlParams params;
    std::string sql =
        "SELECT order_goods_id, order_id, goods_name, goods_type, goods_quantity, goods_unit, "
        "IFNULL(remark,'') AS remark "
        "FROM t_order_goods WHERE order_id = ? ORDER BY order_goods_id ASC";
    SQLPARAMS_PUSH(params, "s", std::string, orderId);
    return sqlSession->executeQuery<PtrOrderGoodsDO>(sql, OrderGoodsMapper(), params);
}

std::list<PtrOrderPathDO> OrderDAO::selectPaths(std::string orderId)
{
    SqlParams params;
    std::string sql =
        "SELECT order_path_id, order_id, type, province, province_name, city, city_name, "
        "IFNULL(district,'') AS district, IFNULL(district_name,'') AS district_name, "
        "IFNULL(address,'') AS address, IFNULL(contact_name,'') AS contact_name, "
        "IFNULL(contact_phone,'') AS contact_phone "
        "FROM t_order_path WHERE order_id = ? ORDER BY order_path_id ASC";
    SQLPARAMS_PUSH(params, "s", std::string, orderId);
    return sqlSession->executeQuery<PtrOrderPathDO>(sql, OrderPathMapper(), params);
}

uint32_t OrderDAO::selectMaxOrderSeq(const std::string& prefix)
{
    SqlParams params;
    std::string sql =
        "SELECT IFNULL(CAST(SUBSTRING(MAX(order_no),12) AS UNSIGNED),0) "
        "FROM t_order WHERE order_no LIKE CONCAT(?, '%')";
    SQLPARAMS_PUSH(params, "s", std::string, prefix);
    return static_cast<uint32_t>(sqlSession->executeQueryNumerical(sql, params));
}

uint32_t OrderDAO::selectAreaCodeByName(const std::string& name, int depth, uint32_t parentCode)
{
    if (name.empty()) return 0;
    SqlParams params;
    std::string sql = "SELECT area_code FROM t_area WHERE area_name = ? AND depth = ?";
    SQLPARAMS_PUSH(params, "s", std::string, name);
    SQLPARAMS_PUSH(params, "i", int, depth);
    if (parentCode > 0)
    {
        sql += " AND parent_code = ?";
        SQLPARAMS_PUSH(params, "ui", uint32_t, parentCode);
    }
    sql += " LIMIT 1";
    return static_cast<uint32_t>(sqlSession->executeQueryNumerical(sql, params));
}

// Update one order by primary key, limited to the given enterprise and the expected update time.
// The update time is used as an optimistic lock, so a concurrent modification is rejected.
int OrderDAO::updateByIdAndEnterpriseAndUpdateTime(const OrderDO& data, int64_t orderId,
	int64_t enterpriseId, const std::string& expectedUpdateTime)
{
	SqlParams params;
	std::ostringstream sql;
	sql << "UPDATE " << data.getTable() << " SET ";
	bool isFirst = true;
	for (auto field : data.getFields())
	{
		if (extractFieldValue(field, &params))
		{
			if (!isFirst) sql << ", ";
			else isFirst = false;
			sql << field->getColumn() << " = ?";
		}
	}
	SQLPARAMS_PUSH(params, "ll", int64_t, orderId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	SQLPARAMS_PUSH(params, "s", std::string, expectedUpdateTime);
	sql << " WHERE order_id = ? AND enterprise_id = ? AND update_time = ?";
	return sqlSession->executeUpdate(sql.str(), params);
}

// Delete the goods of an order
int OrderDAO::deleteGoodsByOrderId(const std::string& orderId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, orderId);
	return sqlSession->executeUpdate("DELETE FROM t_order_goods WHERE order_id = ?", params);
}

// Delete the paths of an order
int OrderDAO::deletePathsByOrderId(const std::string& orderId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, orderId);
	return sqlSession->executeUpdate("DELETE FROM t_order_path WHERE order_id = ?", params);
}

// Select the waybill assigned to an order
PtrOrderWaybillRow OrderDAO::selectWaybillByOrderId(int64_t orderId, int64_t enterpriseId)
{
	const std::string sql =
		"SELECT waybill_id, waybill_number, driver_id, vehicle_id "
		"FROM t_waybill WHERE order_id = ? AND enterprise_id = ? "
		"ORDER BY waybill_id DESC LIMIT 1";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, orderId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	auto* connection = sqlSession->getConnection();
	if (!connection) {
		throw std::runtime_error("Database connection unavailable.");
	}

	std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
	SQL_ARG_EXEC_3(params, statement);
	std::unique_ptr<ResultSet> rows(statement->executeQuery());
	if (!rows->next()) {
		return nullptr;
	}

	auto row = std::make_shared<OrderWaybillRow>();
	row->waybillId = rows->getInt64("waybill_id");
	row->waybillNumber = rows->getString("waybill_number").asStdString();
	row->driverId = rows->getInt64("driver_id");
	row->vehicleId = rows->getInt64("vehicle_id");
	return row;
}

// Update the driver and the vehicle of a waybill
int OrderDAO::updateWaybillAssignment(int64_t waybillId, int64_t driverId, int64_t vehicleId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, driverId);
	SQLPARAMS_PUSH(params, "ll", int64_t, vehicleId);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	return sqlSession->executeUpdate(
		"UPDATE t_waybill SET driver_id = ?, vehicle_id = ?, update_time = NOW() WHERE waybill_id = ?",
		params);
}

// Insert a waybill created by the assignment of a driver
int OrderDAO::insertWaybill(const OrderDO& order, int64_t waybillId, const std::string& waybillNumber,
	int64_t driverId, int64_t vehicleId, int64_t createUserId, const std::string& createUserName)
{
	const std::string sql =
		"INSERT INTO t_waybill (waybill_id, waybill_number, order_id, shipper_id, enterprise_id, "
		"order_type, tax_point, settle_type, driver_id, vehicle_id, receive_amount, payable_amount, "
		"payable_cash_amount, load_time, unload_time, distance, create_user_id, create_user_name) "
		"VALUES (?,?,?,?,?,?,?,10,?,?,?,?,?,?,NULLIF(?,''),COALESCE(?,0),?,?)";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	SQLPARAMS_PUSH(params, "s", std::string, waybillNumber);
	SQLPARAMS_PUSH(params, "ll", int64_t, order.getOrderId());
	SQLPARAMS_PUSH(params, "ll", int64_t, order.getShipperId());
	SQLPARAMS_PUSH(params, "ll", int64_t, order.getEnterpriseId());
	SQLPARAMS_PUSH(params, "i", int, order.getOrderType());
	SQLPARAMS_PUSH(params, "i", int, order.getTaxPoint());
	SQLPARAMS_PUSH(params, "ll", int64_t, driverId);
	SQLPARAMS_PUSH(params, "ll", int64_t, vehicleId);
	SQLPARAMS_PUSH(params, "d", double, order.getSingleTripReceiveAmount());
	SQLPARAMS_PUSH(params, "d", double, order.getSingleTripFreightAmount());
	SQLPARAMS_PUSH(params, "d", double, order.getSingleTripFreightAmount());
	SQLPARAMS_PUSH(params, "s", std::string, order.getLoadTime());
	SQLPARAMS_PUSH(params, "s", std::string, order.getUnloadTime());
	SQLPARAMS_PUSH(params, "ll", int64_t, order.getDistance());
	SQLPARAMS_PUSH(params, "ll", int64_t, createUserId);
	SQLPARAMS_PUSH(params, "s", std::string, createUserName);

	return sqlSession->executeUpdate(sql, params);
}

// Insert one goods item of a waybill
int OrderDAO::insertWaybillGoods(int64_t waybillGoodsId, int64_t waybillId, int64_t orderId,
	const OrderGoodsDO& goods)
{
	const std::string sql =
		"INSERT INTO t_waybill_goods (waybill_goods_id, waybill_id, order_id, order_goods_id, "
		"goods_type, goods_name, goods_quantity, goods_unit, remark) "
		"VALUES (?,?,?,?,?,?,?,?,?)";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillGoodsId);
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, orderId);
	SQLPARAMS_PUSH(params, "ll", int64_t, goods.getOrderGoodsId());
	SQLPARAMS_PUSH(params, "s", std::string, goods.getGoodsType());
	SQLPARAMS_PUSH(params, "s", std::string, goods.getGoodsName());
	SQLPARAMS_PUSH(params, "d", double, goods.getGoodsQuantity());
	SQLPARAMS_PUSH(params, "i", int, goods.getGoodsUnit());
	SQLPARAMS_PUSH(params, "s", std::string, goods.getRemark());
	return sqlSession->executeUpdate(sql, params);
}

// Insert one path item of a waybill
int OrderDAO::insertWaybillPath(int64_t waybillPathId, int64_t waybillId, const OrderPathDO& path)
{
	const std::string sql =
		"INSERT INTO t_waybill_path (waybill_path_id, waybill_id, type, province, province_name, "
		"city, city_name, district, district_name, address, contact_name, contact_phone) "
		"VALUES (?,?,?,?,?,?,?,NULLIF(?,''),NULLIF(?,''),NULLIF(?,''),NULLIF(?,''),NULLIF(?,''))";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, waybillPathId);
	SQLPARAMS_PUSH(params, "s", std::string, std::to_string(waybillId));
	SQLPARAMS_PUSH(params, "i", int, path.getType());
	SQLPARAMS_PUSH(params, "s", std::string, path.getProvince());
	SQLPARAMS_PUSH(params, "s", std::string, path.getProvinceName());
	SQLPARAMS_PUSH(params, "s", std::string, path.getCity());
	SQLPARAMS_PUSH(params, "s", std::string, path.getCityName());
	SQLPARAMS_PUSH(params, "s", std::string, path.getDistrict());
	SQLPARAMS_PUSH(params, "s", std::string, path.getDistrictName());
	SQLPARAMS_PUSH(params, "s", std::string, path.getAddress());
	SQLPARAMS_PUSH(params, "s", std::string, path.getContactName());
	SQLPARAMS_PUSH(params, "s", std::string, path.getContactPhone());
	return sqlSession->executeUpdate(sql, params);
}

// Select the name of a driver
std::string OrderDAO::selectDriverName(int64_t driverId)
{
	if (driverId <= 0) return "";
	SqlParams params;
	std::string sql = "SELECT IFNULL(driver_name,'') FROM t_driver WHERE driver_id = ?";
	SQLPARAMS_PUSH(params, "ll", int64_t, driverId);
	return sqlSession->executeQueryOne<std::string>(sql, OrderStringMapper(), params);
}

// Select the number of a vehicle
std::string OrderDAO::selectVehicleNumber(int64_t vehicleId)
{
	if (vehicleId <= 0) return "";
	SqlParams params;
	std::string sql = "SELECT IFNULL(vehicle_number,'') FROM t_vehicle WHERE vehicle_id = ?";
	SQLPARAMS_PUSH(params, "ll", int64_t, vehicleId);
	return sqlSession->executeQueryOne<std::string>(sql, OrderStringMapper(), params);
}
