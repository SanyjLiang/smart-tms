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
#ifndef _CAR_COST_CATEGORY_DAO_H_
#define _CAR_COST_CATEGORY_DAO_H_

#include "BaseDAO.h"
#include "domain/do/data_selection/CarCostCategoryDO.h"
#include "domain/query/data_selection/CarCostCategoryQuery.h"

#include <list>

/**
 * Data access of the in-transit cost category table t_car_cost_category.
 */
class CarCostCategoryDAO : public BaseDAO
{
public:
	// Select the cost categories by the optional name, type and pay mode
	std::list<PtrCarCostCategoryDO> selectAll(const CarCostCategoryQuery::Wrapper& query);
};

#endif // !_CAR_COST_CATEGORY_DAO_H_
