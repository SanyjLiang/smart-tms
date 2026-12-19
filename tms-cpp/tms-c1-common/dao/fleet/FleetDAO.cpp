/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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

// Build the where clause of the fleet picker query
std::string FleetDAO::queryConditionBuilder(const FleetQuery::Wrapper &query,
                                            const std::string &enterpriseId, SqlParams &params) {
    stringstream sql;
    sql << " WHERE deleted_flag = 0";
    sql << " AND enterprise_id = ?";
    SQLPARAMS_PUSH(params, "s", std::string, enterpriseId);

    // A single keyword is matched against both the fleet name and the captain name
    const std::string keyword = query->fleetName.getValue("");
    if (!keyword.empty()) {
        sql << " AND (fleet_name LIKE CONCAT('%',?,'%') OR captain_name LIKE CONCAT('%',?,'%'))";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }
    return sql.str();
}

//查询车队数目
uint64_t FleetDAO::count(const FleetQuery::Wrapper &query, const std::string &enterpriseId) {
    SqlParams params;
    string sql = "SELECT COUNT(*) FROM t_fleet ";
    sql += queryConditionBuilder(query, enterpriseId, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

// Query the fleet page, only the columns of the C8 response contract are selected
std::list<FleetDO> FleetDAO::selectWithPage(const FleetQuery::Wrapper &query,
                                            const std::string &enterpriseId, uint64_t offset, uint64_t limit) {
    SqlParams params;
    string sql = "SELECT fleet_id,fleet_name,captain_name FROM t_fleet ";
    sql += queryConditionBuilder(query, enterpriseId, params);
    sql += " ORDER BY update_time DESC, fleet_id DESC";
    sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(limit);
    return sqlSession->executeQuery<FleetDO>(sql, FleetMapper(), params);
}
