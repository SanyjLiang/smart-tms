/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 22:15:04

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
#pragma once

#include "SqlSession.h"

#include <memory>
#include <stdexcept>

namespace dataSelection {

inline std::unique_ptr<sql::PreparedStatement> prepareQuery(
    SqlSession& session, const std::string& sql, const SqlParams& params)
{
    auto* connection = session.getConnection();
    if (!connection)
    {
        throw std::runtime_error("Database connection is unavailable");
    }

    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    SQL_ARG_EXEC_3(params, statement);
    return statement;
}

inline uint64_t count(SqlSession& session, const std::string& sql, const SqlParams& params)
{
    auto statement = prepareQuery(session, sql, params);
    std::unique_ptr<sql::ResultSet> result(statement->executeQuery());
    if (!result->next())
    {
        throw std::runtime_error("Count query returned no result");
    }
    return result->getUInt64(1);
}

template<class Row>
std::list<Row> query(SqlSession& session, const std::string& sql,
    const SqlParams& params, const Mapper<Row>& mapper)
{
    auto statement = prepareQuery(session, sql, params);
    std::unique_ptr<sql::ResultSet> result(statement->executeQuery());
    std::list<Row> rows;
    while (result->next())
    {
        rows.push_back(mapper.mapper(result.get()));
    }
    return rows;
}

} // namespace dataSelection
