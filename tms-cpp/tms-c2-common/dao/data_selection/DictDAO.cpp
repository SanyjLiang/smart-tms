/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/26 17:00:00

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
#include "DictValueMapper.h"

#include <string>

namespace
{
	// Explicit column list, never use select *
	constexpr const char* DICT_VALUE_COLUMNS =
		"v.dict_value_id, v.dict_key_id, v.value_code, v.value_name, v.sort ";

	// Escape the LIKE wildcards of the user input, '\' is the escape character
	std::string escapeLike(const std::string& text)
	{
		std::string escaped;
		escaped.reserve(text.size() + 8);
		for (const char ch : text)
		{
			if (ch == '\\' || ch == '%' || ch == '_')
			{
				escaped += '\\';
			}
			escaped += ch;
		}
		return escaped;
	}
}

std::list<PtrDictValueDO> DictDAO::selectValues(const std::string& keyCode,
	const std::string& keyword)
{
	std::string sql =
		"SELECT " + std::string(DICT_VALUE_COLUMNS) +
		"FROM t_dict_key k "
		"INNER JOIN t_dict_value v ON v.dict_key_id = k.dict_key_id "
		"WHERE k.key_code = ? AND k.deleted_flag = 0 AND v.deleted_flag = 0 ";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, keyCode);

	if (!keyword.empty())
	{
		sql += "AND v.value_name LIKE ? ESCAPE '\\\\' ";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + escapeLike(keyword) + "%");
	}
	sql += "ORDER BY v.sort ASC, v.dict_value_id ASC";

	return sqlSession->executeQuery<PtrDictValueDO>(sql, DictValueMapper(), params);
}
