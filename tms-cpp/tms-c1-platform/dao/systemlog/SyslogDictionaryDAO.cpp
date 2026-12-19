/*
 Copyright Zero One Star. All rights reserved.

 @Author: Misira
 @Date: 2026/12/12 14:16:00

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
#include "SyslogDictionaryDAO.h"

#include <memory>
#include <stdexcept>

std::optional<SyslogDictionaryValue> SyslogDictionaryDAO::selectDictionaryValue(
	const std::string& keyCode, const std::string& valueName)
{
	const std::string sql =
		"SELECT v.value_code, v.value_name "
		"FROM t_dict_value v INNER JOIN t_dict_key k ON k.dict_key_id = v.dict_key_id "
		"WHERE k.key_code = ? AND v.value_name = ? "
		"AND k.deleted_flag = 0 AND v.deleted_flag = 0 "
		"LIMIT 2";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, keyCode);
	SQLPARAMS_PUSH(params, "s", std::string, valueName);

	auto* connection = sqlSession->getConnection();
	if (!connection) {
		throw std::runtime_error("Database connection unavailable.");
	}

	std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
	SQL_ARG_EXEC_3(params, statement);
	std::unique_ptr<ResultSet> rows(statement->executeQuery());
	if (!rows->next()) {
		return std::nullopt;
	}

	SyslogDictionaryValue value{
		rows->getString("value_code").asStdString(),
		rows->getString("value_name").asStdString()
	};

	// More than one active entry with the same name makes the lookup ambiguous
	if (rows->next()) {
		throw std::runtime_error("Multiple active dictionary entries: " + keyCode + "/" + valueName);
	}

	return value;
}
