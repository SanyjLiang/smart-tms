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
#ifndef _CAR_COST_CATEGORY_DAO_H_
#define _CAR_COST_CATEGORY_DAO_H_
#include <cstdint>
#include "BaseDAO.h"
#include <list>
#include "domain/do/common/dataselection/CarCostCategoryDO.h"
#include "domain/query/common/dataselection/CostCategoryQuery.h"

class CarCostCategoryDAO : public BaseDAO
{
public:
    // All the three conditions are optional
    std::list<PtrCarCostCategoryDO> queryByCondition(const CostCategoryQuery::Wrapper& query);
};

#endif // !_CAR_COST_CATEGORY_DAO_H_
