#pragma once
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
#include <memory>
#include <stdexcept>
#include "BaseDAO.h"

namespace hermir
{
inline void requireDatabase()
{
	if (!DbInit::getConnPool()) throw std::runtime_error("Database pool is unavailable");
}

class ReadQuery
{
	std::unique_ptr<sql::PreparedStatement> statement;
	std::unique_ptr<sql::ResultSet> result;
public:
	ReadQuery(SqlSession* session, const std::string& sql, const SqlParams& params)
	{
		if (!session || !session->getConnection())
			throw std::runtime_error("Database connection is unavailable");
		statement.reset(session->getConnection()->prepareStatement(sql));
		if (!statement) throw std::runtime_error("Statement is unavailable");
		auto* pstmt = statement.get();
		SQL_ARG_EXEC_3(params, pstmt);
		result.reset(statement->executeQuery());
		if (!result) throw std::runtime_error("Query result is unavailable");
	}

	sql::ResultSet* get() const { return result.get(); }
};

inline std::string buildNamePattern(const std::string& keyword)
{
	std::string pattern = "%";
	for (const char c : keyword)
	{
		if (c == '!' || c == '%' || c == '_') pattern += '!';
		pattern += c;
	}
	return pattern + '%';
}
}
