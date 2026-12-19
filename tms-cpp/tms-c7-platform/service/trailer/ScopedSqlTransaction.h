#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/12/02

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

#include "SqlSession.h"
#include <stdexcept>

class ScopedSqlTransaction
{
    sql::Connection* connection;
    bool active = false;

public:
    explicit ScopedSqlTransaction(SqlSession* session)
        : connection(session ? session->getConnection() : nullptr)
    {
        if (!connection || !connection->getAutoCommit()) {
            throw std::runtime_error("Database transaction unavailable");
        }
        connection->setAutoCommit(false);
        active = true;
    }

    ScopedSqlTransaction(const ScopedSqlTransaction&) = delete;
    ScopedSqlTransaction& operator=(const ScopedSqlTransaction&) = delete;

    ~ScopedSqlTransaction() noexcept
    {
        if (active) {
            try {
                connection->rollback();
                connection->setAutoCommit(true);
            } catch (...) {
                try { connection->close(); } catch (...) {}
            }
        }
    }

    void commit()
    {
        connection->commit();
        active = false;
        try {
            connection->setAutoCommit(true);
        } catch (...) {
            try { connection->close(); } catch (...) {}
        }
    }
};
