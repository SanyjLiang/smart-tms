#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/25 10:00:00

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
#ifndef _CARCOSTCATEGORY_DO_
#define _CARCOSTCATEGORY_DO_

#include <cstdint>
#include "../DoInclude.h"

// Data object mapped to the t_car_cost_category table.
class CarCostCategoryDO : public BaseDO
{
    // Category id (primary key)
    MYSQL_SYNTHESIZE(int64_t, categoryId, CategoryId);
    // Cost type: 10 cash, 20 oil, 30 ETC, 40 urea
    MYSQL_SYNTHESIZE(int, costType, CostType);
    // Category name
    MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
    // Pay mode: 1 cash, 2 oil card, 3 ETC card
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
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
        MYSQL_ADD_FIELD("pay_mode", "i", payMode);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

typedef std::shared_ptr<CarCostCategoryDO> PtrCarCostCategoryDO;

#endif // !_CARCOSTCATEGORY_DO_
