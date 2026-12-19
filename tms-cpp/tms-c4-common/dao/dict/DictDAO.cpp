/*
 Copyright Zero One Star. All rights reserved.

 @Author: George_wang
 @Date: 2026/12/01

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
#include "DictDAO.h"
#include "DbInit.h"
#include "oatpp/web/protocol/http/Http.hpp"

namespace
{
	/**
	 * Borrow one connection from the pool and give it back automatically.
	 */
	auto acquireConnection()
	{
		auto pool = DbInit::getConnPool();
		auto conn = pool ? pool->GetConnection() : nullptr;
		OATPP_ASSERT_HTTP(conn, oatpp::web::protocol::http::Status::CODE_503, "Database unavailable");
		return std::shared_ptr<sql::Connection>(conn, [pool](sql::Connection* connection) {
			pool->ReleaseConnection(connection);
		});
	}
}

std::vector<DictValueItem> DictDAO::queryValueList(const std::string& keyCode, const std::string& keyword)
{
	auto conn = acquireConnection();

	// Join the two tables by dict_key_id, filter logically deleted rows,
	// and read only the three columns the interface needs.
	const std::string sql =
		"SELECT v.dict_value_id, v.value_code, v.value_name, v.sort "
		"FROM t_dict_value v "
		"INNER JOIN t_dict_key k ON k.dict_key_id = v.dict_key_id "
		"WHERE k.key_code = ? "
		"  AND k.deleted_flag = 0 "
		"  AND v.deleted_flag = 0 AND (v.value_name LIKE ? OR v.value_code LIKE ?) "
		"ORDER BY v.sort ASC, v.value_code ASC";

	std::unique_ptr<sql::PreparedStatement> stmt(conn->prepareStatement(sql));
	stmt->setString(1, keyCode);
    stmt->setString(2, "%" + keyword + "%");
    stmt->setString(3, "%" + keyword + "%");

	std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());

	std::vector<DictValueItem> items;
	while (rows->next())
	{
		DictValueItem item;
		item.dictValueId = rows->getUInt64("dict_value_id");
        item.valueCode = rows->getString("value_code").asStdString();
		item.valueName = rows->getString("value_name").asStdString();
		item.sort = rows->getInt("sort");
		items.push_back(std::move(item));
	}
	return items;
}
