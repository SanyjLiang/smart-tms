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
#include "CostCategoryDAO.h"
#include "CostCategoryMapper.h"

// Build the where clause of the in-transit cost category query
std::string CostCategoryDAO::queryConditionBuilder(const CostCategoryQuery::Wrapper& query, SqlParams& params)
{
    stringstream sql;
    sql << " WHERE deleted_flag = 0";

    // A single keyword is matched against the category name
    const std::string keywords = query->keywords.getValue("");
    if (!keywords.empty()) {
        sql << " AND category_name LIKE CONCAT('%',?,'%')";
        SQLPARAMS_PUSH(params, "s", std::string, keywords);
    }
    const int32_t costType = query->costType.getValue(0);
    if (costType > 0) {
        sql << " AND cost_type = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, costType);
    }
    const int32_t payMode = query->payMode.getValue(0);
    if (payMode > 0) {
        sql << " AND pay_mode = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, payMode);
    }
    return sql.str();
}

std::list<CostCategoryDO> CostCategoryDAO::selectByCondition(const CostCategoryQuery::Wrapper& query)
{
    SqlParams params;
    string sql = "SELECT category_id,cost_type,category_name,pay_mode,sort FROM t_car_cost_category ";
    sql += queryConditionBuilder(query, params);
    sql += " ORDER BY sort ASC, category_id ASC";
    return sqlSession->executeQuery<CostCategoryDO>(sql, CostCategoryMapper(), params);
}
