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
#include "stdafx.h"
#include "AreaDAO.h"
#include "Mapper.h"
#include "SelectionDaoUtil.h"

namespace {

class AreaChildRowMapper : public Mapper<AreaChildRow>
{
public:
	AreaChildRow mapper(ResultSet* resultSet) const override
	{
		AreaChildRow row;
		if (!resultSet->isNull("area_code")) {
			row.areaCode = resultSet->getString("area_code").asStdString();
		}
		if (!resultSet->isNull("area_name")) {
			row.areaName = resultSet->getString("area_name").asStdString();
		}
		if (!resultSet->isNull("sub_count")) {
			row.subCount = static_cast<std::int32_t>(resultSet->getInt("sub_count"));
		}
		return row;
	}
};

} // namespace

std::list<AreaChildRow> AreaDAO::selectChildren(const std::string& parentCode, const std::string& areaName)
{
	std::string sql =
		"SELECT a.area_code, a.area_name, "
		"(SELECT COUNT(*) FROM t_area c WHERE c.parent_code = a.area_code) AS sub_count "
		"FROM t_area a WHERE a.parent_code = ? ";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, parentCode);

	if (!areaName.empty()) {
		const std::string pattern = "%" + selection_dao_util::escapeLikePattern(areaName) + "%";
		sql += "AND a.area_name LIKE ? ESCAPE '!' ";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}

	sql += "ORDER BY a.area_code ASC";

	return selection_dao_util::executeQueryList<AreaChildRow>(
		sqlSession, sql, AreaChildRowMapper(), params);
}
