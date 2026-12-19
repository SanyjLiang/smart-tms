/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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
#include "UreaPayDAO.h"
#include <stdexcept>

namespace
{
    using Statement = sql::PreparedStatement;
    using Rows = std::unique_ptr<sql::ResultSet>;

    void bindWaybill(Statement& statement, int position, const CarCostUreaPayDO& expense)
    {
        if (expense.getWaybillIdPtr()) statement.setInt64(position, expense.getWaybillId());
        else statement.setNull(position, sql::DataType::BIGINT);
    }

    void bindRemark(Statement& statement, int position, const CarCostUreaPayDO& expense)
    {
        if (expense.getRemarkPtr()) statement.setString(position, expense.getRemark());
        else statement.setNull(position, sql::DataType::VARCHAR);
    }

    void requireInserted(int affected)
    {
        if (affected != 1) throw std::runtime_error("尿素 insert affected unexpected rows");
    }
}

UreaPayDAO::UreaPayDAO()
{
    // 当前校验允许表情字符，连接字符集必须与数据库的 utf8mb4 一致。
    std::unique_ptr<sql::Statement> statement(connection()->createStatement());
    statement->execute("SET NAMES utf8mb4");
}

UreaPayDAO::~UreaPayDAO()
{
    rollbackTransaction();
}

sql::Connection* UreaPayDAO::connection()
{
    auto conn = sqlSession->getConnection();
    if (!conn || conn->isClosed()) throw std::runtime_error("尿素 database connection unavailable");
    return conn;
}

std::unique_ptr<sql::PreparedStatement> UreaPayDAO::prepare(const std::string& sql)
{
    if (!transactionActive) throw std::logic_error("尿素 operation requires transaction");
    return std::unique_ptr<sql::PreparedStatement>(connection()->prepareStatement(sql));
}

void UreaPayDAO::beginTransaction()
{
    if (transactionActive || !connection()->getAutoCommit())
        throw std::logic_error("尿素 nested transaction is unsupported");
    connection()->setAutoCommit(false);
    transactionActive = true;
}

void UreaPayDAO::commitTransaction()
{
    if (!transactionActive) throw std::logic_error("尿素 transaction is not active");
    // 公共封装会吞掉提交异常；这里直接调用连接，确保提交失败不会返回成功。
    connection()->commit();
    transactionActive = false;
    try { connection()->setAutoCommit(true); }
    catch (...) { try { connection()->close(); } catch (...) {} }
}

void UreaPayDAO::rollbackTransaction() noexcept
{
    if (!transactionActive) return;
    auto conn = sqlSession->getConnection();
    try { conn->rollback(); conn->setAutoCommit(true); }
    catch (...) { try { if (conn) conn->close(); } catch (...) {} }
    transactionActive = false;
}

std::optional<UreaDriverInfo> UreaPayDAO::selectDriver(int64_t driverId)
{
    auto statement = prepare("SELECT driver_id, enterprise_id, driver_name, status, deleted_flag "
        "FROM t_driver WHERE driver_id = ? FOR UPDATE");
    statement->setInt64(1, driverId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return UreaDriverInfo{rows->getInt64(1), rows->getInt64(2), rows->getString(3).asStdString(),
        rows->getInt(4), rows->getBoolean(5)};
}

bool UreaPayDAO::selectVehicle(int64_t vehicleId, int64_t enterpriseId)
{
    auto statement = prepare("SELECT vehicle_id FROM t_vehicle "
        "WHERE vehicle_id = ? AND enterprise_id = ? AND deleted_flag = 0 FOR UPDATE");
    statement->setInt64(1, vehicleId);
    statement->setInt64(2, enterpriseId);
    Rows rows(statement->executeQuery());
    return rows->next();
}

std::optional<UreaCategoryInfo> UreaPayDAO::selectCategory(int64_t categoryId)
{
    auto statement = prepare("SELECT category_id, cost_type, category_name, pay_mode, deleted_flag "
        "FROM t_car_cost_category WHERE category_id = ? LOCK IN SHARE MODE");
    statement->setInt64(1, categoryId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return UreaCategoryInfo{rows->getInt64(1), rows->getInt(2), rows->getString(3).asStdString(),
        rows->getInt(4), rows->getBoolean(5)};
}

std::optional<UreaWaybillInfo> UreaPayDAO::selectWaybill(int64_t waybillId, int64_t enterpriseId)
{
    auto statement = prepare("SELECT driver_id, vehicle_id, waybill_status FROM t_waybill "
        "WHERE waybill_id = ? AND enterprise_id = ? FOR UPDATE");
    statement->setInt64(1, waybillId);
    statement->setInt64(2, enterpriseId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return UreaWaybillInfo{rows->getInt64(1), rows->getInt64(2), rows->getInt(3)};
}

bool UreaPayDAO::selectConfirmed(int64_t waybillId, int64_t enterpriseId)
{
    auto statement = prepare("SELECT confirm_flag FROM t_car_cost_basic_info "
        "WHERE enterprise_id = ? AND waybill_id = ? FOR UPDATE");
    statement->setInt64(1, enterpriseId);
    statement->setInt64(2, waybillId);
    Rows rows(statement->executeQuery());
    bool confirmed = false;
    while (rows->next()) confirmed = rows->getBoolean(1) || confirmed;
    // 参考项目中不存在基本费用记录时，视为尚未确认费用。
    return confirmed;
}

void UreaPayDAO::insertUreaPay(const CarCostUreaPayDO& expense, const std::string& amount)
{
    auto statement = prepare("INSERT INTO t_car_cost_urea_pay "
        "(urea_pay_id, enterprise_id, waybill_id, driver_id, vehicle_id, category_id, cost_type, "
        "category_name, pay_mode, amount, attachment, remark, audit_status, create_user_id, "
        "create_user_name, create_user_type, create_user_type_desc, oil_card_id) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    statement->setInt64(1, expense.getUreaPayId());
    statement->setInt64(2, expense.getEnterpriseId());
    bindWaybill(*statement, 3, expense);
    statement->setInt64(4, expense.getDriverId());
    statement->setInt64(5, expense.getVehicleId());
    statement->setInt64(6, expense.getCategoryId());
    statement->setInt(7, expense.getCostType());
    statement->setString(8, expense.getCategoryName());
    statement->setInt(9, expense.getPayMode());
    // 金额以规范十进制文本绑定，避免再经过一次二进制浮点转换。
    statement->setString(10, amount);
    statement->setString(11, expense.getAttachment());
    bindRemark(*statement, 12, expense);
    statement->setInt(13, expense.getAuditStatus());
    statement->setInt64(14, expense.getCreateUserId());
    statement->setString(15, expense.getCreateUserName());
    statement->setInt(16, expense.getCreateUserType());
    statement->setString(17, expense.getCreateUserTypeDesc());
    if (expense.getOilCardIdPtr()) statement->setInt64(18, expense.getOilCardId());
    else statement->setNull(18, sql::DataType::BIGINT);
    requireInserted(statement->executeUpdate());
}

void UreaPayDAO::insertTabulation(int64_t tabulationId, const CarCostUreaPayDO& expense, const std::string& amount)
{
    auto statement = prepare("INSERT INTO t_car_cost_tabulation "
        "(tabulation_id, enterprise_id, waybill_id, module_id, module_type, amount, audit_status, "
        "driver_id, vehicle_id, category_id, create_user_type, create_user_type_desc, oil_card_id) "
        "VALUES (?, ?, ?, ?, 6, ?, ?, ?, ?, ?, ?, ?, ?)");
    statement->setInt64(1, tabulationId);
    statement->setInt64(2, expense.getEnterpriseId());
    bindWaybill(*statement, 3, expense);
    statement->setInt64(4, expense.getUreaPayId());
    statement->setString(5, amount);
    statement->setInt(6, expense.getAuditStatus());
    statement->setInt64(7, expense.getDriverId());
    statement->setInt64(8, expense.getVehicleId());
    statement->setInt64(9, expense.getCategoryId());
    statement->setInt(10, expense.getCreateUserType());
    statement->setString(11, expense.getCreateUserTypeDesc());
    if (expense.getOilCardIdPtr()) statement->setInt64(12, expense.getOilCardId());
    else statement->setNull(12, sql::DataType::BIGINT);
    requireInserted(statement->executeUpdate());
}


std::optional<UreaOilCardInfo> UreaPayDAO::selectOilCard(int64_t oilCardId, int64_t enterpriseId, const std::string& amount)
{
    // 余额直接以 DECIMAL 比较，不转成浮点数。
    auto statement = prepare("SELECT oil_card_id, master_oil_card_id, use_vehicle_id, type, fuel_type, "
        "deleted_flag, disabled_flag, balance >= CAST(? AS DECIMAL(20,2)) FROM t_oil_card "
        "WHERE oil_card_id = ? AND enterprise_id = ? FOR UPDATE");
    statement->setString(1, amount);
    statement->setInt64(2, oilCardId);
    statement->setInt64(3, enterpriseId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return UreaOilCardInfo{ rows->getInt64(1), rows->getInt64(2), rows->isNull(3) ? 0 : rows->getInt64(3),
        rows->getInt(4), rows->getInt(5), rows->getBoolean(6), rows->getBoolean(7), rows->getBoolean(8) };
}

bool UreaPayDAO::selectConflictingOilCard(int64_t waybillId, int64_t enterpriseId, int fuelType, int64_t oilCardId)
{
    // 表名只来自固定列表，全部业务参数均通过占位符绑定。
    for (const char* table : {"t_car_cost_oil_card_receive", "t_car_cost_oil_pay", "t_car_cost_urea_pay"})
    {
        auto statement = prepare(std::string("SELECT pay.oil_card_id FROM ") + table +
            " pay INNER JOIN t_oil_card card ON card.oil_card_id = pay.oil_card_id "
            "WHERE pay.enterprise_id = ? AND pay.waybill_id = ? AND pay.audit_status <> 3 "
            "AND card.fuel_type = ? AND pay.oil_card_id <> ? LIMIT 1 FOR UPDATE");
        statement->setInt64(1, enterpriseId);
        statement->setInt64(2, waybillId);
        statement->setInt(3, fuelType);
        statement->setInt64(4, oilCardId);
        Rows rows(statement->executeQuery());
        if (rows->next()) return true;
    }
    return false;
}