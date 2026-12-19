#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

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
#ifndef _SELECTION_DAO_UTIL_
#define _SELECTION_DAO_UTIL_

#include "SqlSession.h"
#include <cstdint>
#include <list>
#include <memory>
#include <stdexcept>
#include <string>

namespace selection_dao_util {

// Escape LIKE metacharacters using '!' so behavior is independent of NO_BACKSLASH_ESCAPES.
inline std::string escapeLikePattern(const std::string& raw)
{
	std::string escaped;
	escaped.reserve(raw.size());
	for (char ch : raw) {
		if (ch == '!' || ch == '%' || ch == '_') {
			escaped.push_back('!');
		}
		escaped.push_back(ch);
	}
	return escaped;
}

// Validate session connection and ensure utf8mb4 charset for full Unicode safety.
inline sql::Connection* requireUtf8mb4Connection(SqlSession* session)
{
	if (!session) {
		throw std::runtime_error("Database session is unavailable.");
	}
	sql::Connection* conn = session->getConnection();
	if (!conn) {
		throw std::runtime_error("Database connection is unavailable.");
	}
	std::unique_ptr<sql::Statement> charsetStmt(conn->createStatement());
	charsetStmt->execute("SET NAMES utf8mb4");
	return conn;
}

// Bind SqlParams onto a PreparedStatement in order.
inline void bindSqlParams(sql::PreparedStatement* pstmt, const SqlParams& params)
{
	int pos = 1;
	for (const auto& param : params) {
		if (param.key == "s") {
			pstmt->setString(pos, *static_cast<const std::string*>(param.value.get()));
		}
		else if (param.key == "i") {
			pstmt->setInt(pos, *static_cast<const std::int32_t*>(param.value.get()));
		}
		else if (param.key == "ui") {
			pstmt->setUInt(pos, *static_cast<const std::uint32_t*>(param.value.get()));
		}
		else if (param.key == "ll") {
			pstmt->setInt64(pos, *static_cast<const std::int64_t*>(param.value.get()));
		}
		else if (param.key == "ull") {
			pstmt->setUInt64(pos, *static_cast<const std::uint64_t*>(param.value.get()));
		}
		else if (param.key == "b") {
			pstmt->setBoolean(pos, *static_cast<const bool*>(param.value.get()));
		}
		else if (param.key == "d") {
			pstmt->setDouble(pos, *static_cast<const double*>(param.value.get()));
		}
		else if (param.key == "dt") {
			pstmt->setDateTime(pos, *static_cast<const std::string*>(param.value.get()));
		}
		else {
			throw std::invalid_argument("Unsupported SQL parameter type tag: " + param.key);
		}
		++pos;
	}
}

// Execute a parameterized query using an already-validated utf8mb4 connection.
template<class T, class M>
inline std::list<T> executeQueryListOnConnection(
	sql::Connection* conn, const std::string& sql, const M& mapper, const SqlParams& params)
{
	std::unique_ptr<sql::PreparedStatement> pstmt(conn->prepareStatement(sql));
	bindSqlParams(pstmt.get(), params);
	std::unique_ptr<sql::ResultSet> rs(pstmt->executeQuery());

	std::list<T> rows;
	while (rs->next()) {
		rows.push_back(mapper.mapper(rs.get()));
	}
	return rows;
}

// Execute a parameterized query returning multiple mapped rows, propagating SQL errors.
template<class T, class M>
inline std::list<T> executeQueryList(SqlSession* session, const std::string& sql, const M& mapper, const SqlParams& params)
{
	sql::Connection* conn = requireUtf8mb4Connection(session);
	return executeQueryListOnConnection<T>(conn, sql, mapper, params);
}

// Execute a parameterized query returning at most one mapped row, propagating SQL errors.
template<class T, class M>
inline T executeQueryOneRow(SqlSession* session, const std::string& sql, const M& mapper, const SqlParams& params)
{
	sql::Connection* conn = requireUtf8mb4Connection(session);
	std::unique_ptr<sql::PreparedStatement> pstmt(conn->prepareStatement(sql));
	bindSqlParams(pstmt.get(), params);
	std::unique_ptr<sql::ResultSet> rs(pstmt->executeQuery());

	if (rs->next()) {
		return mapper.mapper(rs.get());
	}
	return T{};
}

// Execute a parameterized COUNT/scalar numerical query, propagating SQL errors.
inline std::uint64_t executeQueryCount(SqlSession* session, const std::string& sql, const SqlParams& params)
{
	sql::Connection* conn = requireUtf8mb4Connection(session);
	std::unique_ptr<sql::PreparedStatement> pstmt(conn->prepareStatement(sql));
	bindSqlParams(pstmt.get(), params);
	std::unique_ptr<sql::ResultSet> rs(pstmt->executeQuery());

	if (rs->next()) {
		return static_cast<std::uint64_t>(rs->getUInt64(1));
	}
	return 0ULL;
}

} // namespace selection_dao_util

#endif // !_SELECTION_DAO_UTIL_
