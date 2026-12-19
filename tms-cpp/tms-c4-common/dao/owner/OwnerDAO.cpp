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
#include "OwnerDAO.h"
#include "ShipperMapper.h"

std::string OwnerDAO::queryConditionBuilder(const OwnerQuery::Wrapper& query, SqlParams& params)
{
    std::string condition = " WHERE deleted_flag = 0 AND disable_flag = 0";
    if (query && query->consignor && !query->consignor->empty())
    {
        // Literal substring matching also handles percent, underscore and backslash.
        condition += " AND LOCATE(?, consignor) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, query->consignor.getValue(""));
    }
    return condition;
}

uint64_t OwnerDAO::countByName(const OwnerQuery::Wrapper& query)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_shipper";
    sql += queryConditionBuilder(query, params);
    auto connection = sqlSession->getConnection();
    NULL_PTR_CHECK(connection, "Database connection unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    return rows->next() ? rows->getUInt64(1) : 0;
}

std::list<PtrShipperDO> OwnerDAO::selectPageByName(const OwnerQuery::Wrapper& query,
    uint64_t offset, uint64_t pageSize)
{
    SqlParams params;
    std::string sql = "SELECT shipper_id, consignor FROM t_shipper";
    sql += queryConditionBuilder(query, params);
    sql += " ORDER BY consignor ASC, shipper_id ASC LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    auto connection = sqlSession->getConnection();
    NULL_PTR_CHECK(connection, "Database connection unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    std::list<PtrShipperDO> result;
    ShipperMapper mapper;
    while (rows->next())
    {
        result.push_back(mapper.mapper(rows.get()));
    }
    return result;
}
