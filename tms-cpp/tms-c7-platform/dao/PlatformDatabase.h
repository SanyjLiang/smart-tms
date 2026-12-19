/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "DbInit.h"
#include <memory>
#include <stdexcept>
#include <variant>
#include <vector>

namespace platformdb {

using Value = std::variant<int64_t, std::string>;
using Values = std::vector<Value>;

// A result set must be destroyed before its prepared statement.
struct Rows {
    std::unique_ptr<sql::PreparedStatement> statement;
    std::unique_ptr<sql::ResultSet> result;
};

class Connection {
public:
    Connection() : pool(DbInit::getConnPool()), connection(pool ? pool->GetConnection() : nullptr)
    {
        if (!connection) throw std::runtime_error("Database unavailable");
    }
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;

    ~Connection()
    {
        if (inTransaction) {
            try { command("ROLLBACK"); }
            catch (...) { try { connection->close(); } catch (...) {} }
        }
        pool->ReleaseConnection(connection);
    }

    void begin()
    {
        command("START TRANSACTION");
        inTransaction = true;
    }

    void commit()
    {
        command("COMMIT");
        inTransaction = false;
    }

    Rows query(const std::string& sql, const Values& values)
    {
        Rows rows;
        rows.statement = prepare(sql, values);
        rows.result.reset(rows.statement->executeQuery());
        return rows;
    }

    void insert(const std::string& sql, const Values& values)
    {
        if (prepare(sql, values)->executeUpdate() != 1)
            throw std::runtime_error("Insert did not affect one row");
    }

private:
    ConnPool* pool;
    sql::Connection* connection;
    bool inTransaction = false;

    void command(const char* sql)
    {
        std::unique_ptr<sql::Statement> statement(connection->createStatement());
        statement->execute(sql);
    }

    std::unique_ptr<sql::PreparedStatement> prepare(const std::string& sql, const Values& values)
    {
        std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
        unsigned int position = 1;
        for (const auto& value : values) {
            if (auto number = std::get_if<int64_t>(&value)) statement->setInt64(position, *number);
            else statement->setString(position, std::get<std::string>(value));
            ++position;
        }
        return statement;
    }
};

} // namespace platformdb
