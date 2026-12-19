/*
 Copyright Zero One Star. All rights reserved.
 @Author: c4 team
 @Date: 2026/12/03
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
#include "DriverDAO.h"
#include "DriverMapper.h"

std::string DriverDAO::queryConditionBuilder(const DriverQuery::Wrapper& query, SqlParams& params)
{
    std::string condition = " WHERE deleted_flag = 0 AND status = 1";
    if (query && query->driverName && !query->driverName->empty())
    {
        // Literal substring matching also handles percent, underscore and backslash.
        condition += " AND LOCATE(?, driver_name) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, query->driverName.getValue(""));
    }
    if (query && query->telephone && !query->telephone->empty()) {
        // Literal substring matching avoids wildcard escaping.
        condition += " AND LOCATE(?, telephone) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, query->telephone.getValue(""));
    }
    return condition;
}

uint64_t DriverDAO::countByName(const DriverQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_driver";
    sql += queryConditionBuilder(query, params);
    auto connection = sqlSession->getConnection();
    NULL_PTR_CHECK(connection, "Database connection unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    return rows->next() ? rows->getUInt64(1) : 0;
}

std::list<PtrDriverDO> DriverDAO::selectPageByName(const DriverQuery::Wrapper& query,
    uint64_t offset, uint64_t pageSize)
{
    SqlParams params;
    std::string sql = "SELECT driver_id, driver_name FROM t_driver";
    sql += queryConditionBuilder(query, params);
    sql += " ORDER BY driver_name ASC, driver_id ASC LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    auto connection = sqlSession->getConnection();
    NULL_PTR_CHECK(connection, "Database connection unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    std::list<PtrDriverDO> result;
    DriverMapper mapper;
    while (rows->next())
    {
        result.push_back(mapper.mapper(rows.get()));
    }
    return result;
}
