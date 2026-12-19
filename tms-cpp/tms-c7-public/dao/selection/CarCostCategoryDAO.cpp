/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/29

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
#include "SelectionDaoUtil.h"

std::list<PtrCarCostCategoryDO> CarCostCategoryDAO::selectAll(
    const std::string& keywords, int32_t costType, int32_t payMode)
{
    std::string sql =
        "SELECT category_id, cost_type, category_name, pay_mode, sort, deleted_flag "
        "FROM t_car_cost_category "
        "WHERE deleted_flag = 0";
    SqlParams params;
    if (!keywords.empty())
    {
        sql += " AND category_name LIKE ? ESCAPE '!'";
        SQLPARAMS_PUSH(params, "s", std::string,
            "%" + selection_dao_util::escapeLikePattern(keywords) + "%");
    }
    if (costType > 0)
    {
        sql += " AND cost_type = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, costType);
    }
    if (payMode > 0)
    {
        sql += " AND pay_mode = ?";
        SQLPARAMS_PUSH(params, "i", int32_t, payMode);
    }
    sql += " ORDER BY sort ASC, category_id ASC";

    sqlSession->setCharset("utf8mb4");
    return selection_dao_util::executeQueryList<PtrCarCostCategoryDO>(
        sqlSession, sql, CarCostCategoryMapper(), params);
}
