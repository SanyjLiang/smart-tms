/*
 Copyright Zero One Star. All rights reserved.

 @Author: rei
 @Date: 2026/11/24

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

#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
    sql::Connection& requireConnection(SqlSession& session)
    {
        auto* connection = session.getConnection();
        if (!connection) {
            throw std::runtime_error("Order database connection unavailable");
        }
        return *connection;
    }

    void bindValue(sql::PreparedStatement& statement, unsigned index, int64_t value)
    {
        statement.setInt64(index, value);
    }

    void bindValue(sql::PreparedStatement& statement, unsigned index, uint64_t value)
    {
        statement.setUInt64(index, value);
    }
    void bindValue(sql::PreparedStatement& statement, unsigned index, int32_t value)
    {
        statement.setInt(index, value);
    }

    void bindValue(sql::PreparedStatement& statement, unsigned index, double value)
    {
        statement.setDouble(index, value);
    }

    void bindValue(sql::PreparedStatement& statement, unsigned index, const std::string& value)
    {
        statement.setString(index, value);
    }

    template<class T>
    void bindValue(sql::PreparedStatement& statement, unsigned index, const std::optional<T>& value)
    {
        if (value) {
            bindValue(statement, index, *value);
        } else {
            statement.setNull(index, 0);
        }
    }

    template<class... Args>
    std::unique_ptr<sql::PreparedStatement> prepare(sql::Connection& connection,
        const std::string& sql, const Args&... args)
    {
        std::unique_ptr<sql::PreparedStatement> statement(connection.prepareStatement(sql));
        unsigned index = 1;
        (bindValue(*statement, index++, args), ...);
        return statement;
    }

    template<class... Args>
    int write(sql::Connection& connection, const std::string& sql, const Args&... args)
    {
        return prepare(connection, sql, args...)->executeUpdate();
    }

    template<class... Args>
    bool exists(sql::Connection& connection, const std::string& sql, const Args&... args)
    {
        const auto statement = prepare(connection, sql, args...);
        std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
        return rows->next();
    }

    template<class Mapper, class... Args>
    auto queryRows(sql::Connection& connection, const std::string& sql, Mapper mapper,
        const Args&... args)
    {
        const auto statement = prepare(connection, sql, args...);
        std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
        std::vector<decltype(mapper(*rows))> values;
        while (rows->next()) {
            values.push_back(mapper(*rows));
        }
        return values;
    }

    std::string text(sql::ResultSet& row, const char* column)
    {
        return row.getString(column).asStdString();
    }

    std::optional<std::string> nullableText(sql::ResultSet& row, const char* column)
    {
        if (row.isNull(column)) {
            return std::nullopt;
        }
        return text(row, column);
    }

    std::optional<std::string> nullable(const std::string& value)
    {
        return value.empty() ? std::nullopt : std::optional<std::string>(value);
    }

    int64_t dbInteger(const std::string& value)
    {
        return std::stoll(value);
    }

    std::optional<int64_t> nullableInteger(const std::string& value)
    {
        return value.empty() ? std::nullopt : std::optional<int64_t>(dbInteger(value));
    }

    std::optional<uint64_t> nullableUnsigned(uint64_t value)
    {
        return value == 0 ? std::nullopt : std::optional<uint64_t>(value);
    }

    OrderRecord mapOrder(sql::ResultSet& row)
    {
        auto order = std::make_shared<OrderDO>();
        order->setOrderId(row.getUInt64("order_id"));
        order->setEnterpriseId(row.getUInt64("enterprise_id"));
        order->setOrderNo(text(row, "order_no"));
        order->setShipperId(row.getUInt64("shipper_id"));
        order->setScheduleId(row.isNull("schedule_id") ? 0 : row.getUInt64("schedule_id"));
        order->setOrderType(row.getInt("order_type"));
        order->setSplitTransportFlag(row.getInt("split_transport_flag"));
        order->setNftEnterpriseId(row.isNull("nft_enterprise_id") ? 0 : row.getUInt64("nft_enterprise_id"));
        order->setBusinessTypeCode(row.getInt("business_type_code"));
        order->setContainerBusinessTypeId(row.isNull("container_business_type_id") ? 0 : row.getUInt64("container_business_type_id"));
        order->setCabinetId(row.isNull("cabinet_id") ? 0 : row.getUInt64("cabinet_id"));
        order->setAreaId(text(row, "area_id"));
        order->setDistance(text(row, "distance"));
        order->setStatus(row.getInt("status"));
        order->setScheduleFlag(row.getInt("schedule_flag"));
        order->setTaxPoint(row.getInt("tax_point"));
        order->setSingleTripReceiveAmount(text(row, "single_trip_receive_amount"));
        order->setSingleTripFreightAmount(text(row, "single_trip_freight_amount"));
        order->setLoadTime(text(row, "load_time"));
        order->setUnloadTime(text(row, "unload_time"));
        order->setLatestPackingTime(text(row, "latest_packing_time"));
        order->setShipperContact(text(row, "shipper_contact"));
        order->setShipperOrderNumber(text(row, "shipper_order_number"));
        order->setRemark(text(row, "remark"));
        order->setCreateUserName(nullableText(row, "create_user_name").value_or(""));
        order->setCreateTime(text(row, "create_time"));
        order->setUpdateTime(text(row, "update_time"));
        return {order, text(row, "shipper_name"), text(row, "schedule_name"),
            nullableText(row, "company_name"), order->getCreateUserName(), order->getCreateTime()};
    }

    OrderGoodsDO mapGoods(sql::ResultSet& row)
    {
        return {row.getUInt64("order_goods_id"), text(row, "order_id"), text(row, "goods_name"),
            text(row, "goods_type"), static_cast<double>(row.getDouble("goods_quantity")), row.getInt("goods_unit"),
            nullableText(row, "remark"), static_cast<double>(row.getDouble("goods_remain"))};
    }

    OrderPathDO mapPath(sql::ResultSet& row)
    {
        return {row.getUInt64("order_path_id"), text(row, "order_id"), row.getInt("type"),
            text(row, "province"), text(row, "province_name"), text(row, "city"),
            text(row, "city_name"), nullableText(row, "district"), nullableText(row, "district_name"),
            nullableText(row, "address"), nullableText(row, "contact_name"),
            nullableText(row, "contact_phone"), nullableText(row, "longitude"),
            nullableText(row, "latitude")};
    }

    OrderWaybillRow mapAssignment(sql::ResultSet& row)
    {
        return {row.getUInt64("waybill_id"), text(row, "waybill_number"), row.getUInt64("driver_id"),
            nullableText(row, "driver_name"), row.getUInt64("vehicle_id"),
            nullableText(row, "vehicle_number")};
    }

    template<class... Args>
    void writeOrder(sql::Connection& connection, const std::string& sql, const OrderDO& order,
        const Args&... args)
    {
        const auto affected = write(connection, sql, order.getShipperId(),
            order.getScheduleId(), order.getBusinessTypeCode(),
            nullableUnsigned(order.getContainerBusinessTypeId()), nullableUnsigned(order.getCabinetId()),
            nullable(order.getAreaId()), nullableInteger(order.getDistance()),
            nullable(order.getLoadTime()), nullable(order.getUnloadTime()),
            nullable(order.getLatestPackingTime()), nullable(order.getShipperContact()),
            nullable(order.getShipperOrderNumber()), order.getTaxPoint(), order.getSingleTripReceiveAmount(),
            order.getSingleTripFreightAmount(), nullable(order.getRemark()),
            nullable(order.getContainerLocation()), nullable(order.getPlacingLocation()),
            nullable(order.getUnloadingLocation()), nullable(order.getReturnContainerLocation()), args...);
        if (affected != 1) {
            throw std::runtime_error("Order write did not affect one row");
        }
    }

    void insertPath(sql::Connection& connection, const std::string& sql, uint64_t pathId,
        const std::string& parentId, const OrderPathDO& path)
    {
        write(connection, sql, pathId, parentId, path.type, path.province, path.provinceName,
            path.city, path.cityName, path.district, path.districtName, path.address,
            path.contactName, path.contactPhone, path.longitude, path.latitude);
    }

    constexpr auto PATH_COLUMNS =
        "type, province, province_name, city, city_name, district, district_name, address, "
        "contact_name, contact_phone, longitude, latitude";
}

OrderDAO::OrderDAO() : connection(requireConnection(session))
{
    std::unique_ptr<sql::Statement> statement(connection.createStatement());
    statement->execute("SET NAMES utf8mb4");
}

OrderDAO::~OrderDAO()
{
    if (inTransaction) {
        resetConnection(true);
    }
}

void OrderDAO::beginTransaction()
{
    connection.setAutoCommit(false);
    inTransaction = true;
}

void OrderDAO::commit()
{
    connection.commit();
    inTransaction = false;
    resetConnection(false);
}

void OrderDAO::resetConnection(bool rollback) noexcept
{
    try {
        if (rollback) {
            connection.rollback();
        }
        connection.setAutoCommit(true);
    } catch (...) {
        // Do not return an unclean transaction to the pool.
        try {
            connection.close();
        } catch (...) {
        }
    }
}

std::optional<std::string> OrderDAO::queryAuthorizedEmployee(uint64_t employeeId,
    uint64_t enterpriseId, const std::string& permission)
{
    auto names = queryRows(connection,
        "SELECT e.actual_name FROM t_employee e "
        "WHERE e.employee_id=? AND e.enterprise_id=? AND e.deleted_flag=0 "
        "AND e.disabled_flag=0 AND e.leave_flag=0 AND (e.administrator_flag=1 OR EXISTS ("
        "SELECT 1 FROM t_role_employee re "
        "JOIN t_role r ON r.role_id=re.role_id AND r.enterprise_id=e.enterprise_id "
        "JOIN t_role_menu rm ON rm.role_id=r.role_id "
        "JOIN t_menu m ON m.menu_id=rm.menu_id "
        "WHERE re.employee_id=e.employee_id AND m.perms_identifier=? "
        "AND m.deleted_flag=0 AND m.disabled_flag=0))",
        [](sql::ResultSet& row) { return text(row, "actual_name"); },
        employeeId, enterpriseId, permission);
    return names.empty() ? std::nullopt : std::optional<std::string>(std::move(names.front()));
}

bool OrderDAO::hasDispatcher(uint64_t employeeId, uint64_t enterpriseId)
{
    return exists(connection, "SELECT 1 FROM t_employee WHERE employee_id=? AND enterprise_id=? "
        "AND disabled_flag=0 AND deleted_flag=0 AND leave_flag=0", employeeId, enterpriseId);
}

bool OrderDAO::hasShipper(uint64_t shipperId, uint64_t enterpriseId)
{
    return exists(connection, "SELECT 1 FROM t_shipper WHERE shipper_id=? AND enterprise_id=? "
        "AND disable_flag=0 AND deleted_flag=0", shipperId, enterpriseId);
}

bool OrderDAO::hasBusinessType(uint64_t businessTypeId, uint64_t enterpriseId)
{
    return exists(connection, "SELECT 1 FROM t_material_business_type WHERE business_type_id=? "
        "AND (enterprise_id=? OR enterprise_id IS NULL) AND disabled_flag=0 AND deleted_flag=0",
        businessTypeId, enterpriseId);
}

bool OrderDAO::hasCabinet(uint64_t cabinetId, uint64_t enterpriseId)
{
    return exists(connection, "SELECT 1 FROM t_material_cabinet WHERE cabinet_id=? "
        "AND (enterprise_id=? OR enterprise_id IS NULL) AND disabled_flag=0 AND deleted_flag=0",
        cabinetId, enterpriseId);
}

std::optional<std::string> OrderDAO::queryAreaName(int64_t areaCode, std::optional<int64_t> parentCode,
    std::optional<int32_t> depth)
{
    const auto names = queryRows(connection,
        "SELECT area_name FROM t_area WHERE area_code=? AND (? IS NULL OR parent_code=?) "
        "AND (? IS NULL OR depth=?)",
        [](sql::ResultSet& row) { return text(row, "area_name"); },
        areaCode, parentCode, parentCode, depth, depth);
    return names.empty() ? std::nullopt : std::optional<std::string>(names.front());
}

OrderRecord OrderDAO::queryOrder(uint64_t orderId, uint64_t enterpriseId, bool lock)
{
    const std::string sql =
        "SELECT o.order_id, o.enterprise_id, o.order_no, o.shipper_id, o.schedule_id, "
        "o.order_type, o.split_transport_flag, o.nft_enterprise_id, o.business_type_code, "
        "o.container_business_type_id, o.cabinet_id, o.area_id, o.distance, o.status, "
        "o.schedule_flag, o.tax_point, o.single_trip_receive_amount, o.single_trip_freight_amount, "
        "o.load_time, o.unload_time, o.latest_packing_time, o.shipper_contact, "
        "o.shipper_order_number, o.remark, o.update_time, o.create_user_name, o.create_time, "
        "s.short_name AS shipper_name, "
        "e.actual_name AS schedule_name, ent.enterprise_name AS company_name FROM t_order o "
        "LEFT JOIN t_shipper s ON s.shipper_id=o.shipper_id AND s.enterprise_id=o.enterprise_id "
        "LEFT JOIN t_employee e ON e.employee_id=o.schedule_id AND e.enterprise_id=o.enterprise_id "
        "LEFT JOIN t_oa_enterprise ent ON ent.enterprise_id=o.enterprise_id "
        "WHERE o.order_id=? AND o.enterprise_id=? AND o.deleted_flag=0";
    auto matches = queryRows(connection, lock ? sql + " FOR UPDATE OF o" : sql, mapOrder,
        orderId, enterpriseId);
    return matches.empty() ? OrderRecord{} : std::move(matches.front());
}

std::vector<OrderGoodsDO> OrderDAO::queryGoods(const std::string& orderId)
{
    return queryRows(connection, "SELECT g.order_goods_id, g.order_id, g.goods_name, g.goods_type, "
        "g.goods_quantity, g.goods_unit, g.remark, g.goods_quantity - COALESCE(("
        "SELECT SUM(wg.goods_quantity) FROM t_waybill_goods wg "
        "JOIN t_waybill w ON w.waybill_id=wg.waybill_id AND w.waybill_status<>50 "
        "WHERE wg.order_goods_id=g.order_goods_id),0) AS goods_remain "
        "FROM t_order_goods g WHERE g.order_id=? ORDER BY g.order_goods_id",
        mapGoods, orderId);
}

std::vector<OrderPathDO> OrderDAO::queryPaths(const std::string& orderId)
{
    return queryRows(connection, std::string("SELECT order_path_id, order_id, ") + PATH_COLUMNS
        + " FROM t_order_path WHERE order_id=? ORDER BY type, order_path_id", mapPath, orderId);
}

std::vector<OrderCostDO> OrderDAO::queryCosts(uint64_t orderId)
{
    return queryRows(connection,
        "SELECT order_cost_id, cost_item_id, cost_item_type, category, cost_item_name, cost_amount "
        "FROM t_order_cost WHERE order_id=? AND deleted_flag=0 ORDER BY order_cost_id",
        [](sql::ResultSet& row) {
            return OrderCostDO{row.getUInt64("order_cost_id"), row.getUInt64("cost_item_id"),
                row.getInt("cost_item_type"), row.getInt("category"), text(row, "cost_item_name"),
                static_cast<double>(row.getDouble("cost_amount"))};
        }, orderId);
}

std::vector<OrderWaybillRow> OrderDAO::queryAssignments(uint64_t orderId, uint64_t enterpriseId)
{
    return queryRows(connection,
        "SELECT w.waybill_id, w.waybill_number, w.driver_id, d.driver_name, w.vehicle_id, v.vehicle_number "
        "FROM t_waybill w "
        "LEFT JOIN t_driver d ON d.driver_id=w.driver_id AND d.enterprise_id=w.enterprise_id "
        "LEFT JOIN t_vehicle v ON v.vehicle_id=w.vehicle_id AND v.enterprise_id=w.enterprise_id "
        "WHERE w.order_id=? AND w.enterprise_id=? AND w.waybill_status<>50 ORDER BY w.waybill_id",
        mapAssignment, orderId, enterpriseId);
}

std::vector<uint64_t> OrderDAO::queryReferencedGoods(uint64_t orderId, uint64_t enterpriseId)
{
    return queryRows(connection,
        "SELECT DISTINCT g.order_goods_id FROM t_waybill w "
        "JOIN t_waybill_goods g ON g.waybill_id=w.waybill_id AND g.order_id=w.order_id "
        "WHERE w.order_id=? AND w.enterprise_id=?",
        [](sql::ResultSet& row) { return row.getUInt64("order_goods_id"); }, orderId, enterpriseId);
}

std::optional<OrderWaybillRow> OrderDAO::queryAssignablePair(uint64_t driverId, uint64_t vehicleId,
    uint64_t enterpriseId)
{
    auto pairs = queryRows(connection,
        "SELECT d.driver_id, d.driver_name, v.vehicle_id, v.vehicle_number FROM t_driver_vehicle link "
        "JOIN t_driver d ON d.driver_id=link.driver_id JOIN t_vehicle v ON v.vehicle_id=link.vehicle_id "
        "WHERE link.driver_id=? AND link.vehicle_id=? AND d.enterprise_id=? AND v.enterprise_id=? "
        "AND d.deleted_flag=0 AND d.status=1 AND d.audit_status=2 AND d.id_card_license_status=0 "
        "AND v.deleted_flag=0 AND v.disabled_flag=0 AND v.audit_status=2 FOR SHARE",
        [](sql::ResultSet& row) {
            return OrderWaybillRow{0, {}, row.getUInt64("driver_id"), nullableText(row, "driver_name"),
                row.getUInt64("vehicle_id"), nullableText(row, "vehicle_number")};
        }, driverId, vehicleId, enterpriseId, enterpriseId);
    return pairs.empty() ? std::nullopt : std::optional<OrderWaybillRow>(std::move(pairs.front()));
}

void OrderDAO::insertOrder(const OrderDO& order)
{
    writeOrder(connection,
        "INSERT INTO t_order (shipper_id,schedule_id,business_type_code,container_business_type_id,"
        "cabinet_id,area_id,distance,load_time,unload_time,latest_packing_time,shipper_contact,"
        "shipper_order_number,tax_point,single_trip_receive_amount,single_trip_freight_amount,remark,"
        "container_location,placing_location,unloading_location,return_container_location,"
        "order_id,enterprise_id,order_no,order_type,status,create_user_id,create_user_name) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,LEFT(?,100),LEFT(?,100),LEFT(?,100),LEFT(?,100),"
        "?,?,?,?,?,?,?)",
        order, order.getOrderId(), order.getEnterpriseId(), order.getOrderNo(),
        order.getOrderType(), order.getStatus(), order.getCreateUserId(),
        order.getCreateUserName());
}

void OrderDAO::updateOrder(const OrderDO& order)
{
    writeOrder(connection,
        "UPDATE t_order SET shipper_id=?,schedule_id=?,business_type_code=?,container_business_type_id=?,"
        "cabinet_id=?,area_id=?,distance=?,load_time=?,unload_time=?,latest_packing_time=?,shipper_contact=?,"
        "shipper_order_number=?,tax_point=?,single_trip_receive_amount=?,single_trip_freight_amount=?,remark=?,"
        "container_location=LEFT(?,100),placing_location=LEFT(?,100),"
        "unloading_location=LEFT(?,100),return_container_location=LEFT(?,100),"
        "update_user_id=?,update_time=GREATEST(CURRENT_TIMESTAMP,update_time + INTERVAL 1 SECOND) "
        "WHERE order_id=? AND enterprise_id=? AND deleted_flag=0",
        order, order.getUpdateUserId(), order.getOrderId(),
        order.getEnterpriseId());
}

void OrderDAO::insertGoods(const OrderGoodsDO& goods)
{
    write(connection, "INSERT INTO t_order_goods (order_goods_id,order_id,goods_name,goods_type,"
        "goods_quantity,goods_unit,remark) VALUES (?,?,?,?,?,?,?)",
        goods.orderGoodsId, goods.orderId, goods.goodsName, goods.goodsType, goods.goodsQuantity,
        goods.goodsUnit, goods.remark);
}

void OrderDAO::updateGoods(const OrderGoodsDO& goods)
{
    write(connection, "UPDATE t_order_goods SET goods_name=?,goods_type=?,goods_quantity=?,"
        "goods_unit=?,remark=? WHERE order_goods_id=? AND order_id=?",
        goods.goodsName, goods.goodsType, goods.goodsQuantity, goods.goodsUnit, goods.remark,
        goods.orderGoodsId, goods.orderId);
}

void OrderDAO::removeGoods(uint64_t goodsId, const std::string& orderId)
{
    write(connection, "DELETE FROM t_order_goods WHERE order_goods_id=? AND order_id=?", goodsId, orderId);
}

void OrderDAO::replacePaths(const std::string& orderId, const std::vector<OrderPathDO>& paths)
{
    write(connection, "DELETE FROM t_order_path WHERE order_id=?", orderId);
    const auto sql = std::string("INSERT INTO t_order_path (order_path_id,order_id,") + PATH_COLUMNS
        + ") VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
    for (const auto& path : paths) {
        insertPath(connection, sql, path.orderPathId, orderId, path);
    }
}

void OrderDAO::insertWaybill(const OrderDO& order, uint64_t orderId, const OrderWaybillRow& waybill,
    uint64_t employeeId, const std::string& employeeName)
{
    write(connection,
        "INSERT INTO t_waybill (waybill_id,waybill_number,order_id,shipper_id,enterprise_id,order_type,"
        "tax_point,nft_enterprise_id,settle_type,driver_id,vehicle_id,receive_amount,payable_amount,payable_cash_amount,"
        "load_time,unload_time,distance,create_user_id,create_user_name) "
        "VALUES (?,?,?,?,?,?,?,?,10,?,?,?,?,?,?,?,COALESCE(?,0),?,?)",
        waybill.waybillId, waybill.waybillNumber, orderId, order.getShipperId(),
        order.getEnterpriseId(), order.getOrderType(), order.getTaxPoint(),
        order.getNftEnterpriseId(), waybill.driverId, waybill.vehicleId,
        order.getSingleTripReceiveAmount(), order.getSingleTripFreightAmount(),
        order.getSingleTripFreightAmount(), order.getLoadTime(), nullable(order.getUnloadTime()),
        nullableInteger(order.getDistance()),
        employeeId, employeeName);
}

void OrderDAO::insertWaybillGoods(uint64_t id, uint64_t waybillId, uint64_t orderId,
    const OrderGoodsDO& goods)
{
    write(connection, "INSERT INTO t_waybill_goods (waybill_goods_id,waybill_id,order_id,"
        "order_goods_id,goods_type,goods_name,goods_quantity,goods_unit,remark) "
        "VALUES (?,?,?,?,?,?,?,?,?)", id, waybillId, orderId, goods.orderGoodsId,
        goods.goodsType, goods.goodsName, goods.goodsQuantity, goods.goodsUnit, goods.remark);
}

void OrderDAO::insertWaybillPath(uint64_t id, uint64_t waybillId, const OrderPathDO& path)
{
    const auto sql = std::string("INSERT INTO t_waybill_path (waybill_path_id,waybill_id,") + PATH_COLUMNS
        + ") VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)";
    insertPath(connection, sql, id, std::to_string(waybillId), path);
}

void OrderDAO::insertWaybillFreightFees(uint64_t waybillId, uint64_t payableId, uint64_t receivableId,
    const OrderDO& order)
{
    constexpr int64_t CASH_COST_ITEM = 21;
    constexpr int64_t FREIGHT_RECEIVE_ITEM = 1;
    const auto payable = order.getSingleTripFreightAmount();
    const auto receivable = order.getSingleTripReceiveAmount();
    if (std::stod(payable) != 0 && write(connection,
        "INSERT INTO t_waybill_cost (waybill_cost_id,waybill_id,cost_item_id,cost_item_type,"
        "cost_item_category,cost_item_name,cost_amount) "
        "SELECT ?,?,cost_item_id,type,category,name,? FROM t_cost_item "
        "WHERE cost_item_id=? AND type=1 AND category=1 AND deleted_flag=0",
        payableId, waybillId, payable, CASH_COST_ITEM) != 1) {
        throw std::runtime_error("Payable freight cost item is unavailable");
    }
    if (std::stod(receivable) != 0 && write(connection,
        "INSERT INTO t_waybill_receive_cost (waybill_receive_cost_id,waybill_id,cost_item_id,cost_item_type,"
        "cost_item_category,cost_item_name,cost_amount) "
        "SELECT ?,?,cost_item_id,type,category,name,? FROM t_cost_item "
        "WHERE cost_item_id=? AND type=50 AND category=1 AND deleted_flag=0",
        receivableId, waybillId, receivable, FREIGHT_RECEIVE_ITEM) != 1) {
        throw std::runtime_error("Receivable freight cost item is unavailable");
    }
}

void OrderDAO::markAssigned(uint64_t orderId, uint64_t enterpriseId, uint64_t employeeId)
{
    const auto affected = write(connection, "UPDATE t_order SET schedule_flag=1,update_user_id=?,"
        "update_time=GREATEST(CURRENT_TIMESTAMP,update_time + INTERVAL 1 SECOND) "
        "WHERE order_id=? AND enterprise_id=? AND deleted_flag=0", employeeId, orderId, enterpriseId);
    if (affected != 1) {
        throw std::runtime_error("Order assignment did not affect one row");
    }
}
