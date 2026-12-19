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
#include "EtcPayDAO.h"
#include <stdexcept>

namespace
{
    using Statement = sql::PreparedStatement;
    using Rows = std::unique_ptr<sql::ResultSet>;

    void bindWaybill(Statement& statement, int position, const EtcPayDO& expense)
    {
        if (expense.getWaybillIdPtr()) statement.setInt64(position, expense.getWaybillId());
        else statement.setNull(position, sql::DataType::BIGINT);
    }

    void bindRemark(Statement& statement, int position, const EtcPayDO& expense)
    {
        if (expense.getRemarkPtr()) statement.setString(position, expense.getRemark());
        else statement.setNull(position, sql::DataType::VARCHAR);
    }

    void requireInserted(int affected)
    {
        if (affected != 1) throw std::runtime_error("ETC insert affected unexpected rows");
    }

    void requireUpdated(int affected)
    {
        // 查询时已锁定并核验记录；重复提交相同内容时 MySQL 可以返回零个变化行。
        if (affected < 0 || affected > 1) throw std::runtime_error("ETC update affected unexpected rows");
    }
}

EtcPayDAO::EtcPayDAO()
{
    // 当前校验允许表情字符，连接字符集必须与数据库的 utf8mb4 一致。
    std::unique_ptr<sql::Statement> statement(connection()->createStatement());
    statement->execute("SET NAMES utf8mb4");
}

EtcPayDAO::~EtcPayDAO()
{
    rollbackTransaction();
}

sql::Connection* EtcPayDAO::connection()
{
    auto conn = sqlSession->getConnection();
    if (!conn || conn->isClosed()) throw std::runtime_error("ETC database connection unavailable");
    return conn;
}

std::unique_ptr<sql::PreparedStatement> EtcPayDAO::prepare(const std::string& sql)
{
    if (!transactionActive) throw std::logic_error("ETC operation requires transaction");
    return std::unique_ptr<sql::PreparedStatement>(connection()->prepareStatement(sql));
}

void EtcPayDAO::beginTransaction()
{
    if (transactionActive || !connection()->getAutoCommit())
        throw std::logic_error("ETC nested transaction is unsupported");
    connection()->setAutoCommit(false);
    transactionActive = true;
}

void EtcPayDAO::commitTransaction()
{
    if (!transactionActive) throw std::logic_error("ETC transaction is not active");
    // 公共封装会吞掉提交异常；这里直接调用连接，确保提交失败不会返回成功。
    connection()->commit();
    transactionActive = false;
    try { connection()->setAutoCommit(true); }
    catch (...) { try { connection()->close(); } catch (...) {} }
}

void EtcPayDAO::rollbackTransaction() noexcept
{
    if (!transactionActive) return;
    auto conn = sqlSession->getConnection();
    try { conn->rollback(); conn->setAutoCommit(true); }
    catch (...) { try { if (conn) conn->close(); } catch (...) {} }
    transactionActive = false;
}

std::optional<EtcDriverInfo> EtcPayDAO::selectDriver(int64_t driverId)
{
    auto statement = prepare("SELECT driver_id, enterprise_id, driver_name, status, deleted_flag "
        "FROM t_driver WHERE driver_id = ? FOR UPDATE");
    statement->setInt64(1, driverId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return EtcDriverInfo{rows->getInt64(1), rows->getInt64(2), rows->getString(3).asStdString(),
        rows->getInt(4), rows->getBoolean(5)};
}

bool EtcPayDAO::selectVehicle(int64_t vehicleId, int64_t enterpriseId)
{
    auto statement = prepare("SELECT vehicle_id FROM t_vehicle "
        "WHERE vehicle_id = ? AND enterprise_id = ? AND deleted_flag = 0 FOR UPDATE");
    statement->setInt64(1, vehicleId);
    statement->setInt64(2, enterpriseId);
    Rows rows(statement->executeQuery());
    return rows->next();
}

std::optional<EtcCategoryInfo> EtcPayDAO::selectCategory(int64_t categoryId)
{
    auto statement = prepare("SELECT category_id, cost_type, category_name, pay_mode, deleted_flag "
        "FROM t_car_cost_category WHERE category_id = ? LOCK IN SHARE MODE");
    statement->setInt64(1, categoryId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return EtcCategoryInfo{rows->getInt64(1), rows->getInt(2), rows->getString(3).asStdString(),
        rows->getInt(4), rows->getBoolean(5)};
}

std::optional<EtcWaybillInfo> EtcPayDAO::selectWaybill(int64_t waybillId, int64_t enterpriseId)
{
    auto statement = prepare("SELECT driver_id, vehicle_id, waybill_status FROM t_waybill "
        "WHERE waybill_id = ? AND enterprise_id = ? FOR UPDATE");
    statement->setInt64(1, waybillId);
    statement->setInt64(2, enterpriseId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    return EtcWaybillInfo{rows->getInt64(1), rows->getInt64(2), rows->getInt(3)};
}

bool EtcPayDAO::selectConfirmed(int64_t waybillId, int64_t enterpriseId)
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

PtrEtcPayDO EtcPayDAO::selectEtcPay(int64_t etcPayId, int64_t enterpriseId, int64_t driverId)
{
    auto statement = prepare("SELECT etc_pay_id, enterprise_id, waybill_id, driver_id, vehicle_id, "
        "category_id, cost_type, category_name, pay_mode, amount, attachment, remark, audit_status "
        "FROM t_car_cost_etc_pay WHERE etc_pay_id = ? AND enterprise_id = ? AND driver_id = ? FOR UPDATE");
    statement->setInt64(1, etcPayId);
    statement->setInt64(2, enterpriseId);
    statement->setInt64(3, driverId);
    Rows rows(statement->executeQuery());
    if (!rows->next()) return nullptr;
    auto expense = std::make_shared<EtcPayDO>();
    expense->setEtcPayId(rows->getInt64(1));
    expense->setEnterpriseId(rows->getInt64(2));
    if (!rows->isNull(3)) expense->setWaybillId(rows->getInt64(3));
    expense->setDriverId(rows->getInt64(4));
    expense->setVehicleId(rows->getInt64(5));
    expense->setCategoryId(rows->getInt64(6));
    expense->setCostType(rows->getInt(7));
    expense->setCategoryName(rows->getString(8).asStdString());
    expense->setPayMode(rows->getInt(9));
    expense->setAmount(rows->getDouble(10));
    if (!rows->isNull(11)) expense->setAttachment(rows->getString(11).asStdString());
    if (!rows->isNull(12)) expense->setRemark(rows->getString(12).asStdString());
    expense->setAuditStatus(rows->getInt(13));
    return expense;
}

std::optional<EtcTabulationInfo> EtcPayDAO::selectTabulation(const EtcPayDO& expense)
{
    auto statement = prepare("SELECT tabulation_id, audit_status FROM t_car_cost_tabulation "
        "WHERE enterprise_id = ? AND driver_id = ? AND module_id = ? AND module_type = 5 LIMIT 2 FOR UPDATE");
    statement->setInt64(1, expense.getEnterpriseId());
    statement->setInt64(2, expense.getDriverId());
    statement->setInt64(3, expense.getEtcPayId());
    Rows rows(statement->executeQuery());
    if (!rows->next()) return std::nullopt;
    EtcTabulationInfo summary{rows->getInt64(1), rows->getInt(2)};
    if (rows->next()) throw std::runtime_error("ETC has duplicate tabulations");
    return summary;
}

void EtcPayDAO::insertEtcPay(const EtcPayDO& expense, const std::string& amount)
{
    auto statement = prepare("INSERT INTO t_car_cost_etc_pay "
        "(etc_pay_id, enterprise_id, waybill_id, driver_id, vehicle_id, category_id, cost_type, "
        "category_name, pay_mode, amount, attachment, remark, audit_status, create_user_id, "
        "create_user_name, create_user_type, create_user_type_desc) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    statement->setInt64(1, expense.getEtcPayId());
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
    requireInserted(statement->executeUpdate());
}

void EtcPayDAO::insertTabulation(int64_t tabulationId, const EtcPayDO& expense, const std::string& amount)
{
    auto statement = prepare("INSERT INTO t_car_cost_tabulation "
        "(tabulation_id, enterprise_id, waybill_id, module_id, module_type, amount, audit_status, "
        "driver_id, vehicle_id, category_id, create_user_type, create_user_type_desc) "
        "VALUES (?, ?, ?, ?, 5, ?, ?, ?, ?, ?, ?, ?)");
    statement->setInt64(1, tabulationId);
    statement->setInt64(2, expense.getEnterpriseId());
    bindWaybill(*statement, 3, expense);
    statement->setInt64(4, expense.getEtcPayId());
    statement->setString(5, amount);
    statement->setInt(6, expense.getAuditStatus());
    statement->setInt64(7, expense.getDriverId());
    statement->setInt64(8, expense.getVehicleId());
    statement->setInt64(9, expense.getCategoryId());
    statement->setInt(10, expense.getCreateUserType());
    statement->setString(11, expense.getCreateUserTypeDesc());
    requireInserted(statement->executeUpdate());
}

void EtcPayDAO::updateEtcPay(const EtcPayDO& expense, const std::string& amount)
{
    // 编辑只改金额、凭证和备注；运单、车辆、分类及审核信息保持原值。
    auto statement = prepare("UPDATE t_car_cost_etc_pay SET amount = ?, attachment = ?, remark = ? "
        "WHERE etc_pay_id = ? AND enterprise_id = ? AND driver_id = ? AND audit_status = 1");
    statement->setString(1, amount);
    statement->setString(2, expense.getAttachment());
    bindRemark(*statement, 3, expense);
    statement->setInt64(4, expense.getEtcPayId());
    statement->setInt64(5, expense.getEnterpriseId());
    statement->setInt64(6, expense.getDriverId());
    requireUpdated(statement->executeUpdate());
}

void EtcPayDAO::updateTabulation(int64_t tabulationId, const EtcPayDO& expense, const std::string& amount)
{
    auto statement = prepare("UPDATE t_car_cost_tabulation SET amount = ? WHERE tabulation_id = ? "
        "AND enterprise_id = ? AND driver_id = ? AND module_id = ? AND module_type = 5 AND audit_status = 1");
    statement->setString(1, amount);
    statement->setInt64(2, tabulationId);
    statement->setInt64(3, expense.getEnterpriseId());
    statement->setInt64(4, expense.getDriverId());
    statement->setInt64(5, expense.getEtcPayId());
    requireUpdated(statement->executeUpdate());
}
