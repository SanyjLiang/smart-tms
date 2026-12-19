/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 22:15:04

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
#include "BracketDAO.h"
#include "BracketMapper.h"
#include "DataSelectionSql.h"

std::string BracketDAO::queryConditionBuilder(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId,
    SqlParams& params)
{
    std::string condition =
        " WHERE b.enterprise_id = ? AND b.deleted_flag = 0 AND b.audit_status = 2"
        " AND (b.expire_time IS NULL OR b.expire_time >= CURRENT_DATE)"
        " AND NOT EXISTS (SELECT 1 FROM t_vehicle v"
        " WHERE v.bracket_id = b.bracket_id AND v.enterprise_id = b.enterprise_id"
        " AND v.deleted_flag = 0 AND v.disabled_flag = 0 AND v.vehicle_id <> ?)";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    const uint64_t vehicleId = query->vehicleId.getValue(0);
    SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);

    const std::string keyword = query->bracketNo.getValue("");
    if (!keyword.empty())
    {
        condition += " AND LOCATE(?, b.bracket_no) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }

    return condition;
}

uint64_t BracketDAO::count(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_bracket b";
    sql += queryConditionBuilder(query, enterpriseId, params);
    return dataSelection::count(*sqlSession, sql, params);
}

std::list<PtrBracketDO> BracketDAO::selectWithPage(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT b.bracket_id, b.bracket_no, COALESCE(b.type, '') AS bracket_type FROM t_bracket b";
    sql += queryConditionBuilder(query, enterpriseId, params);

    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    sql += " ORDER BY b.bracket_id ASC LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);

    return dataSelection::query<PtrBracketDO>(*sqlSession, sql, params, BracketMapper());
}
