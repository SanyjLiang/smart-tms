/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/28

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
#include <utility>

// Keep each write and its related checks on the same database connection.
class SqlTransaction final
{
public:
    SqlTransaction()
    {
        if (!m_session.getConnection()) {
            throw std::runtime_error("No database connection is available");
        }
        m_conn = m_session.getConnection();
        std::unique_ptr<sql::Statement> statement(m_conn->createStatement());
        statement->execute("SET NAMES utf8mb4");
        m_conn->setAutoCommit(false);
    }

    SqlTransaction(const SqlTransaction&) = delete;
    SqlTransaction& operator=(const SqlTransaction&) = delete;

    ~SqlTransaction() noexcept
    {
        if (!m_active) return;
        try {
            m_conn->rollback();
            m_conn->setAutoCommit(true);
        } catch (...) {
            discardConnection();
        }
    }

    template<class ReadRow>
    auto queryOne(const std::string& sql, const SqlParams& params, ReadRow readRow)
        -> decltype(readRow(std::declval<ResultSet&>()))
    {
        auto statement = prepare(sql, params);
        std::unique_ptr<ResultSet> result(statement->executeQuery());
        if (result->next()) return readRow(*result);
        return {};
    }

    bool exists(const std::string& sql, const SqlParams& params)
    {
        return queryOne(sql, params, [](ResultSet&) { return true; });
    }

    int execute(const std::string& sql, const SqlParams& params)
    {
        return prepare(sql, params)->executeUpdate();
    }

    void commit()
    {
        m_conn->commit();
        m_active = false;
        try {
            m_conn->setAutoCommit(true);
        } catch (...) {
            discardConnection();
        }
    }

private:
    std::unique_ptr<sql::PreparedStatement> prepare(const std::string& query, const SqlParams& params)
    {
        std::unique_ptr<sql::PreparedStatement> statement(m_conn->prepareStatement(query));
        SQL_ARG_EXEC_3(params, statement);
        return statement;
    }

    void discardConnection() noexcept
    {
        try {
            m_conn->close();
        } catch (...) {
        }
    }

    SqlSession m_session;
    sql::Connection* m_conn = nullptr;
    bool m_active = true;
};
