#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:52:32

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
#ifndef _CAR_COST_CATEGORY_DO_
#define _CAR_COST_CATEGORY_DO_

#include "../DoInclude.h"

/*
 * 示例数据库实体类
 */
class CarCostCategoryDO : public BaseDO
{
    // Category id
    MYSQL_SYNTHESIZE(long long, categoryId, CategoryId);
    // Cost type: 10 cash, 20 oil, 30 ETC, 40 urea
    MYSQL_SYNTHESIZE(int, costType, CostType);
    // Category name
    MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
    // Pay mode: 1 cash, 2 oil card, 3 ETC card
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
    // Sort order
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
        MYSQL_ADD_FIELD_PK("category_id", "l", categoryId);
        MYSQL_ADD_FIELD("cost_type", "i", costType);
        MYSQL_ADD_FIELD("category_name", "s", categoryName);
        MYSQL_ADD_FIELD("pay_mode", "i", payMode);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

// 给CarCostCategoryDO智能指针设定一个别名方便使用
typedef std::shared_ptr<CarCostCategoryDO> PtrCarCostCategoryDO;
#endif // !_SAMPLE_DO_
