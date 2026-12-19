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
#include "BracketListDAO.h"
#include "BracketListMapper.h"
#include "SelectionSearch.h"
#include "SelectionSql.h"

namespace {
void appendFilters(std::string& sql, SqlParams& params, int64_t enterpriseId,
    const std::string& keyword, uint64_t vehicleId)
{
    if (enterpriseId <= 0) throw std::invalid_argument("Invalid enterprise ID");
    // 按企业筛选未删除且审核通过的未过期挂车，并排除已绑定在其他启用车辆上的挂车
    sql +=
        " WHERE b.enterprise_id = ? AND b.deleted_flag = 0 AND b.audit_status = 2"
        " AND (b.expire_time IS NULL OR b.expire_time >= CURRENT_DATE)"
        " AND NOT EXISTS (SELECT 1 FROM t_vehicle v"
        " WHERE v.bracket_id = b.bracket_id AND v.enterprise_id = b.enterprise_id"
        " AND v.deleted_flag = 0 AND v.disabled_flag = 0 AND v.vehicle_id <> ?)";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);
    if (!keyword.empty())
    {
        sql += " AND b.bracket_no LIKE ? ESCAPE '!'";
        const auto pattern = makeSelectionSearchPattern(keyword);
        SQLPARAMS_PUSH(params, "s", std::string, pattern);
    }
}
}

uint64_t BracketListDAO::count(int64_t enterpriseId, const std::string& keyword, uint64_t vehicleId)
{
    std::string sql = "SELECT COUNT(*) FROM t_bracket b";
    SqlParams params;
    appendFilters(sql, params, enterpriseId, keyword, vehicleId);
    return selection_sql::count(sqlSession, sql, params);
}

std::list<PtrBracketDO> BracketListDAO::selectAll(int64_t enterpriseId,
    const std::string& keyword, uint64_t offset, uint64_t pageSize, uint64_t vehicleId)
{
    if (pageSize == 0) throw std::invalid_argument("Page size must be positive");
    std::string sql = "SELECT b.bracket_id, b.bracket_no, COALESCE(b.type, '') AS type FROM t_bracket b";
    SqlParams params;
    appendFilters(sql, params, enterpriseId, keyword, vehicleId);
    sql += " ORDER BY b.bracket_id LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    return selection_sql::select<PtrBracketDO>(sqlSession, sql, BracketListMapper(), params);
}
