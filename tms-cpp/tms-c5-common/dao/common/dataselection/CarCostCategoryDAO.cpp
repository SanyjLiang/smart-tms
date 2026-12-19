/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
 @Date: 2026/11/28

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

namespace
{
    class CarCostCategoryMapper : public Mapper<PtrCarCostCategoryDO>
    {
    public:
        PtrCarCostCategoryDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<CarCostCategoryDO>();
            data->setCategoryId(rs->getInt64("category_id"));
            data->setCostType(rs->getInt("cost_type"));
            data->setCategoryName(rs->getString("category_name"));
            data->setPayMode(rs->getBoolean("pay_mode"));
            data->setSort(rs->getInt("sort"));
            data->setDeletedFlag(rs->getInt("deleted_flag"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

std::list<PtrCarCostCategoryDO> CarCostCategoryDAO::queryByCondition(const CostCategoryQuery::Wrapper& query)
{
    std::string sql = "SELECT category_id,cost_type,category_name,pay_mode,sort,deleted_flag,create_time,update_time "
                      "FROM t_car_cost_category WHERE deleted_flag=0";
    SqlParams params;
    if (query->costType.getValue(0) != 0)
    {
        sql += " AND cost_type=?";
        SQLPARAMS_PUSH(params, "i", int, query->costType.getValue(0));
    }
    if (query->payMode.getValue(-1) != -1)
    {
        sql += " AND pay_mode=?";
        SQLPARAMS_PUSH(params, "i", int, query->payMode.getValue(-1));
    }
    if (query->keywords && !query->keywords->empty())
    {
        sql += " AND category_name LIKE CONCAT('%',?,'%')";
        SQLPARAMS_PUSH(params, "s", std::string, query->keywords.getValue({}));
    }
    sql += " ORDER BY sort,category_id";
    return sqlSession->executeQuery<PtrCarCostCategoryDO>(sql, CarCostCategoryMapper(), params);
}
