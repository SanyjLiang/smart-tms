/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#include "CarCostCategoryDAO.h"
#include "CarCostCategoryMapper.h"

#include <string>

namespace
{
	// Explicit column list, never use select *
	constexpr const char* CATEGORY_COLUMNS =
		"category_id, cost_type, category_name, pay_mode, sort, "
		"deleted_flag, create_time, update_time ";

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

std::list<PtrCarCostCategoryDO> CarCostCategoryDAO::selectAll(
	const CarCostCategoryQuery::Wrapper& query)
{
	std::string sql =
		"SELECT " + std::string(CATEGORY_COLUMNS) +
		"FROM t_car_cost_category WHERE deleted_flag = 0 ";

	SqlParams params;
	if (query)
	{
		const std::string keywords = query->keywords.getValue("");
		if (!keywords.empty())
		{
			sql += "AND category_name LIKE ? ESCAPE '\\\\' ";
			SQLPARAMS_PUSH(params, "s", std::string, "%" + escapeLike(keywords) + "%");
		}

		const int32_t costType = query->costType.getValue(0);
		if (costType > 0)
		{
			sql += "AND cost_type = ? ";
			SQLPARAMS_PUSH(params, "i", int32_t, costType);
		}

		const int32_t payMode = query->payMode.getValue(0);
		if (payMode > 0)
		{
			sql += "AND pay_mode = ? ";
			SQLPARAMS_PUSH(params, "i", int32_t, payMode);
		}
	}

	sql += "ORDER BY sort ASC, category_id ASC";

	return sqlSession->executeQuery<PtrCarCostCategoryDO>(
		sql, CarCostCategoryMapper(), params);
}
