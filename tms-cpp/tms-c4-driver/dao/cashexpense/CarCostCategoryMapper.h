#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/29 10:00:00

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
#ifndef _CARCOSTCATEGORYMAPPER_H_
#define _CARCOSTCATEGORYMAPPER_H_

#include "Mapper.h"
#include "domain/do/car-cost/CarCostCategoryDO.h"

// Map one row of the cost category table into a CarCostCategoryDO object.
class CarCostCategoryMapper : public Mapper<PtrCarCostCategoryDO>
{
public:
    PtrCarCostCategoryDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<CarCostCategoryDO>();
        data->setCategoryId(resultSet->getInt64("category_id"));
        data->setCostType(resultSet->getInt("cost_type"));
        data->setCategoryName(resultSet->getString("category_name").asStdString());
        data->setPayMode(resultSet->getInt("pay_mode"));
        data->setSort(resultSet->getInt("sort"));
        data->setDeletedFlag(resultSet->getInt("deleted_flag"));
        data->setCreateTime(resultSet->getString("create_time").asStdString());
        data->setUpdateTime(resultSet->getString("update_time").asStdString());
        return data;
    }
};

#endif // !_CARCOSTCATEGORYMAPPER_H_
