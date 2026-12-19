#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "SqlSession.h"
#include <memory>
#include <stdexcept>

namespace selection_sql {
inline std::unique_ptr<sql::PreparedStatement> prepare(SqlSession* session, const std::string& query,
    const SqlParams& params)
{
    if (!session || !session->getConnection()) throw std::runtime_error("Database connection is unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(session->getConnection()->prepareStatement(query));
    SQL_ARG_EXEC_3(params, statement);
    return statement;
}

inline uint64_t count(SqlSession* session, const std::string& query, const SqlParams& params)
{
    auto statement = prepare(session, query, params);
    std::unique_ptr<sql::ResultSet> result(statement->executeQuery());
    if (!result->next()) throw std::runtime_error("Expected a numerical query result");
    return result->getUInt64(1);
}

template<class Row, class RowMapper>
std::list<Row> select(SqlSession* session, const std::string& query, const RowMapper& mapper, const SqlParams& params)
{
    auto statement = prepare(session, query, params);
    std::unique_ptr<sql::ResultSet> result(statement->executeQuery());
    std::list<Row> rows;
    while (result->next()) rows.push_back(mapper.mapper(result.get()));
    return rows;
}

inline int update(SqlSession* session, const std::string& query, const SqlParams& params)
{
    auto statement = prepare(session, query, params);
    return statement->executeUpdate();
}
}
