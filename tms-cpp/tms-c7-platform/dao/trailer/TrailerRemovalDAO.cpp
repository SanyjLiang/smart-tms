/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/12/02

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
#include "TrailerRemovalDAO.h"
#include "TrailerSql.h"

bool TrailerRemovalDAO::lockTrailer(std::uint64_t enterpriseId, std::uint64_t bracketId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, bracketId);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, enterpriseId);
    auto stmt = selection_sql::prepare(sqlSession,
        "SELECT bracket_id FROM t_bracket WHERE bracket_id=? AND enterprise_id=? AND deleted_flag=0 FOR UPDATE", params);
    std::unique_ptr<sql::ResultSet> row(stmt->executeQuery());
    return row->next();
}

bool TrailerRemovalDAO::hasVehicleBinding(std::uint64_t bracketId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, bracketId);
    auto stmt = selection_sql::prepare(sqlSession,
        "SELECT vehicle_id FROM t_vehicle WHERE bracket_id=? AND deleted_flag=0 LIMIT 1 FOR UPDATE", params);
    std::unique_ptr<sql::ResultSet> row(stmt->executeQuery());
    return row->next();
}

int TrailerRemovalDAO::markDeleted(std::uint64_t enterpriseId, std::uint64_t bracketId,
    std::uint64_t operatorId, const std::string& operatorName)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, operatorId);
    SQLPARAMS_PUSH(params, "s", std::string, operatorName);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, bracketId);
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, enterpriseId);
    return selection_sql::update(sqlSession,
        "UPDATE t_bracket SET deleted_flag=1,update_user_id=?,update_user_name=?,update_time=CURRENT_TIMESTAMP "
        "WHERE bracket_id=? AND enterprise_id=? AND deleted_flag=0", params);
}
