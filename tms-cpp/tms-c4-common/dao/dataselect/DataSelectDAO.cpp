/*
 Copyright Zero One Star. All rights reserved.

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
#include "DataSelectDAO.h"
#include "DbInit.h"

#include <memory>

namespace {
std::shared_ptr<sql::Connection> acquireConnection()
{
    auto* pool = DbInit::getConnPool();
    if (!pool) throw DataSelectDbUnavailable();
    sql::Connection* conn = nullptr;
    try {
        conn = pool->GetConnection();
    } catch (const sql::SQLException&) {
        throw DataSelectDbUnavailable();
    }
    if (!conn) throw DataSelectDbUnavailable();
    return {conn, [pool](sql::Connection* c) { pool->ReleaseConnection(c); }};
}

template<class Row, class Binder, class Reader>
std::vector<Row> queryRows(const char* statement, Binder bind, Reader read)
{
    // 智能指针在异常和正常结束时均将连接归还连接池。
    auto conn = acquireConnection();
    try {
        std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(statement));
        bind(*stmt);
        std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
        std::vector<Row> result;
        while (rows->next()) result.push_back(read(*rows));
        return result;
    } catch (const sql::SQLException& e) {
        // SQLSTATE 的 08 类及连接丢失错误属于数据库不可用，返回 503。
        if (e.getSQLState().compare(0, 2, "08") == 0 || e.getErrorCode() == 2006 || e.getErrorCode() == 2013) {
            throw DataSelectDbUnavailable();
        }
        // 不把驱动的原始错误，SQL，参数值或凭证发送给调用方。
        throw DataSelectDbQueryFailed();
    }
}
}

std::vector<DataSelectCategoryRow> DataSelectDAO::listCategories(std::int32_t costType, std::int32_t payMode, const std::string& keywords) const
{
    return queryRows<DataSelectCategoryRow>(
        "SELECT category_id, category_name, cost_type, pay_mode, sort FROM t_car_cost_category "
        "WHERE (?=0 OR cost_type=?) AND (?=0 OR pay_mode=?) AND INSTR(category_name, ?) > 0 AND deleted_flag = 0 ORDER BY sort ASC, category_id ASC",
        [&](sql::PreparedStatement& stmt) {
            stmt.setInt(1, costType);
            stmt.setInt(2, costType);
            stmt.setInt(3, payMode);
            stmt.setInt(4, payMode);
            stmt.setString(5, keywords);
        },
        [](sql::ResultSet& row) {
            return DataSelectCategoryRow{row.getInt64(1), row.getString(2).asStdString(), row.getInt(3), row.getInt(4), row.getInt(5)};
        });
}

std::vector<DataSelectOilCardRow> DataSelectDAO::listOilCards(std::int64_t driverId, std::uint64_t enterpriseId) const
{
    return queryRows<DataSelectOilCardRow>(
        "SELECT oil_card_id, oil_card_no FROM t_oil_card "
        "WHERE use_driver_id = ? AND (?=0 OR enterprise_id=?) AND deleted_flag = 0 AND disabled_flag = 0 ORDER BY oil_card_id ASC",
        [&](sql::PreparedStatement& stmt) {
            stmt.setInt64(1, driverId);
            stmt.setUInt64(2, enterpriseId);
            stmt.setUInt64(3, enterpriseId);
        },
        [](sql::ResultSet& row) {
            return DataSelectOilCardRow{row.getInt64(1), row.getString(2).asStdString()};
        });
}

std::vector<DataSelectBankCardRow> DataSelectDAO::listBankCards(std::int64_t driverId) const
{
    return queryRows<DataSelectBankCardRow>(
        "SELECT bank_id, bank_name "
        "FROM t_driver_bank WHERE driver_id = ? AND deleted_flag = 0 ORDER BY default_flag DESC, bank_id ASC",
        [driverId](sql::PreparedStatement& stmt) { stmt.setInt64(1, driverId); },
        [](sql::ResultSet& row) {
            return DataSelectBankCardRow{row.getInt64(1), row.getString(2).asStdString()};
        });
}
