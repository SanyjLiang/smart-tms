#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#ifndef _CAR_COST_CATEGORY_MAPPER_H_
#define _CAR_COST_CATEGORY_MAPPER_H_

#include "Mapper.h"
#include "domain/do/data_selection/CarCostCategoryDO.h"

/**
 * Map one in-transit cost category row into CarCostCategoryDO.
 */
class CarCostCategoryMapper : public Mapper<PtrCarCostCategoryDO>
{
public:
	PtrCarCostCategoryDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<CarCostCategoryDO>();
		data->setCategoryId(resultSet->getUInt64("category_id"));
		data->setCostType(resultSet->getInt("cost_type"));
		data->setCategoryName(std::string(resultSet->getString("category_name")));
		data->setPayMode(resultSet->getInt("pay_mode"));
		data->setSort(resultSet->isNull("sort") ? 0 : resultSet->getInt("sort"));
		data->setDeletedFlag(resultSet->isNull("deleted_flag") ? 0 : resultSet->getInt("deleted_flag"));
		data->setCreateTime(resultSet->isNull("create_time")
			? std::string()
			: std::string(resultSet->getString("create_time")));
		data->setUpdateTime(resultSet->isNull("update_time")
			? std::string()
			: std::string(resultSet->getString("update_time")));
		return data;
	}
};

#endif // !_CAR_COST_CATEGORY_MAPPER_H_
