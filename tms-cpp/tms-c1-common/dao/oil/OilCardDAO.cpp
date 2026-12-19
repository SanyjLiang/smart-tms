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
#include "OilCardDAO.h"
#include "OilCardMapper.h"

// Build the where clause of the oil card picker query
std::string OilCardDAO::queryConditionBuilder(const OilCardQuery::Wrapper& query, SqlParams& params)
{
    stringstream sql;
    // Only the valid oil cards of the given driver are returned
    sql << " WHERE use_driver_id = ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, query->driverId.getValue(0));
    sql << " AND deleted_flag = 0 AND disabled_flag = 0";

    // The enterprise is an optional filter, 0 means all enterprises
    const uint64_t enterpriseId = query->enterpriseId.getValue(0);
    if (enterpriseId > 0) {
        sql << " AND enterprise_id = ?";
        SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    }
    return sql.str();
}

std::list<OilCardDO> OilCardDAO::selectByCondition(const OilCardQuery::Wrapper& query)
{
    SqlParams params;
    string sql = "SELECT oil_card_id,oil_card_no FROM t_oil_card ";
    sql += queryConditionBuilder(query, params);
    sql += " ORDER BY oil_card_id";
    return sqlSession->executeQuery<OilCardDO>(sql, OilCardMapper(), params);
}
