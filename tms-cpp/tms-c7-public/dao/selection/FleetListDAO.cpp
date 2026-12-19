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
#include "stdafx.h"
#include "FleetListDAO.h"
#include "FleetListMapper.h"
#include "SelectionSearch.h"
#include "SelectionSql.h"

namespace {
void appendFilters(std::string& sql, SqlParams& params, int64_t enterpriseId,
    const std::string& keyword)
{
    if (enterpriseId <= 0) throw std::invalid_argument("Invalid enterprise ID");
    sql += " WHERE enterprise_id = ? AND deleted_flag = 0 AND audit_status = 2";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    if (!keyword.empty())
    {
        sql += " AND (fleet_name LIKE ? ESCAPE '!' OR captain_name LIKE ? ESCAPE '!')";
        const auto pattern = makeSelectionSearchPattern(keyword);
        SQLPARAMS_PUSH(params, "s", std::string, pattern);
        SQLPARAMS_PUSH(params, "s", std::string, pattern);
    }
}
}

uint64_t FleetListDAO::count(int64_t enterpriseId, const std::string& keyword)
{
    std::string sql = "SELECT COUNT(*) FROM t_fleet";
    SqlParams params;
    appendFilters(sql, params, enterpriseId, keyword);
    return selection_sql::count(sqlSession, sql, params);
}

std::list<PtrFleetDO> FleetListDAO::selectAll(int64_t enterpriseId,
    const std::string& keyword, uint64_t offset, uint64_t pageSize)
{
    if (pageSize == 0) throw std::invalid_argument("Page size must be positive");
    std::string sql = "SELECT fleet_id, fleet_name, captain_name FROM t_fleet";
    SqlParams params;
    appendFilters(sql, params, enterpriseId, keyword);
    sql += " ORDER BY fleet_id LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    return selection_sql::select<PtrFleetDO>(sqlSession, sql, FleetListMapper(), params);
}
