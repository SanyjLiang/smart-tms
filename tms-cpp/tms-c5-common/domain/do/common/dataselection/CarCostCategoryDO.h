#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
 @Date: 2026/11/25 16:38:39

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
#include <cstdint>
#include "../../DoInclude.h"

/**
 * CarCostCategory data object, mapped to table t_car_cost_category.
 */
class CarCostCategoryDO : public BaseDO
{
	// Primary key, Category id
	MYSQL_SYNTHESIZE(int64_t, categoryId, CategoryId);
	// Cost type
	MYSQL_SYNTHESIZE(int, costType, CostType);
	// Category name
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	// Pay mode
	MYSQL_SYNTHESIZE(bool, payMode, PayMode);
	// Sort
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
		MYSQL_ADD_FIELD_PK("category_id", "ll", categoryId);
		MYSQL_ADD_FIELD("cost_type", "i", costType);
		MYSQL_ADD_FIELD("category_name", "s", categoryName);
		MYSQL_ADD_FIELD("pay_mode", "b", payMode);
		MYSQL_ADD_FIELD("sort", "i", sort);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<CarCostCategoryDO> PtrCarCostCategoryDO;

#endif // !_CAR_COST_CATEGORY_DO_H_
