/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 14:32:59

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
#include "FleetDAO.h"
#include "FleetMapper.h"
#include "DataSelectionSql.h"

std::string FleetDAO::queryConditionBuilder(
    const FleetNameQuery::Wrapper& query,
    int64_t enterpriseId,
    SqlParams& params)
{
    std::string condition = " WHERE enterprise_id = ? AND deleted_flag = 0 AND audit_status = 2";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

    const std::string keyword = query->fleetName.getValue("");
    if (!keyword.empty())
    {
        condition += " AND (LOCATE(?, fleet_name) > 0 OR LOCATE(?, captain_name) > 0)";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }

    return condition;
}

uint64_t FleetDAO::count(
    const FleetNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_fleet";
    sql += queryConditionBuilder(query, enterpriseId, params);
    return dataSelection::count(*sqlSession, sql, params);
}

std::list<PtrFleetDO> FleetDAO::selectWithPage(
    const FleetNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT fleet_id, fleet_name, COALESCE(captain_name, '') AS captain_name FROM t_fleet";
    sql += queryConditionBuilder(query, enterpriseId, params);

    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    sql += " ORDER BY fleet_id ASC LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);

    return dataSelection::query<PtrFleetDO>(*sqlSession, sql, params, FleetMapper());
}
