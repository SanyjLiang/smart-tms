/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#include "CommonLookupDAO.h"
#include "CommonLookupMapper.h"
#include "DbInit.h"
#include "oatpp/web/protocol/http/Http.hpp"

namespace {
auto acquireConnection() {
    auto pool = DbInit::getConnPool();
    auto conn = pool ? pool->GetConnection() : nullptr;
    OATPP_ASSERT_HTTP(conn, oatpp::web::protocol::http::Status::CODE_503, "Database unavailable");
    return std::shared_ptr<sql::Connection>(conn, [pool](sql::Connection* connection) {
        pool->ReleaseConnection(connection);
    });
}
}

std::list<PtrEmployeeDO> CommonLookupDAO::selectNames(
    const EmployeeNameQuery::Wrapper& query, std::int64_t employeeId) {
    auto conn = acquireConnection();
    std::string sql =
        "SELECT e.employee_id, e.actual_name FROM t_employee e "
        "JOIN t_employee caller ON caller.enterprise_id = e.enterprise_id "
        "WHERE caller.employee_id = ? "
        "AND caller.deleted_flag = 0 AND caller.disabled_flag = 0 AND caller.leave_flag = 0 "
        "AND e.deleted_flag = 0 AND e.disabled_flag = 0 AND e.leave_flag = 0 ";
    if (query->actualName) sql += "AND LOCATE(?, e.actual_name) > 0 ";
    if (query->departmentId) sql += "AND e.department_id = ? ";
    sql += "ORDER BY e.actual_name, e.employee_id";
    std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(sql));
    unsigned int index = 1;
    stmt->setInt64(index++, employeeId);
    if (query->actualName) stmt->setString(index++, *query->actualName);
    if (query->departmentId) stmt->setUInt64(index, *query->departmentId);
    std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
    std::list<PtrEmployeeDO> names;
    EmployeeNameMapper mapper;
    while (rows->next()) names.push_back(mapper.mapper(rows.get()));
    return names;
}

PtrFileDO CommonLookupDAO::selectFileByKey(const std::string& fileKey) {
    auto conn = acquireConnection();
    std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(
        "SELECT file_key, file_name FROM t_file WHERE file_key = ?"));
    stmt->setString(1, fileKey);
    std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
    return rows->next() ? FileAccessMapper().mapper(rows.get()) : nullptr;
}
