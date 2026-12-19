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
#ifndef _CAR_COST_CATEGORY_DO_H_
#define _CAR_COST_CATEGORY_DO_H_

#include "../DoInclude.h"

/**
 * In-transit cost category data object, maps to table t_car_cost_category.
 */
class CarCostCategoryDO : public BaseDO
{
	// Cost category ID
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	// Cost type
	MYSQL_SYNTHESIZE(int, costType, CostType);
	// Cost category name
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	// Payment mode
	MYSQL_SYNTHESIZE(int, payMode, PayMode);
	// Sort number
	MYSQL_SYNTHESIZE(int, sort, Sort);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	CarCostCategoryDO() : BaseDO("t_car_cost_category")
	{
		MYSQL_ADD_FIELD_PK("category_id", "ull", categoryId);
		MYSQL_ADD_FIELD("cost_type", "i", costType);
		MYSQL_ADD_FIELD("category_name", "s", categoryName);
		MYSQL_ADD_FIELD("pay_mode", "i", payMode);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, true);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<CarCostCategoryDO> PtrCarCostCategoryDO;

#endif // !_CAR_COST_CATEGORY_DO_H_
