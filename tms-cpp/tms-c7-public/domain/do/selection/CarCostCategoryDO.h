#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/24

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
#ifndef TMS_CARCOSTCATEGORYDO_H
#define TMS_CARCOSTCATEGORYDO_H

#include "../DoInclude.h"
#include <cstdint>

class CarCostCategoryDO : public BaseDO
{
    // Database column: category_id.
    MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
    // Database column: cost_type.
    MYSQL_SYNTHESIZE(int32_t, costType, CostType);
    // Database column: category_name.
    MYSQL_SYNTHESIZE(std::string, categoryName, CategoryName);
    // Database column: pay_mode.
    MYSQL_SYNTHESIZE(int32_t, payMode, PayMode);
    // Database column: sort.
    MYSQL_SYNTHESIZE(int32_t, sort, Sort);
    // Database column: deleted_flag.
    MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
    // Database column: create_time.
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // Database column: update_time.
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
public:
    CarCostCategoryDO() : BaseDO("t_car_cost_category")
    {
        MYSQL_ADD_FIELD_PK("category_id", "ull", categoryId);
        MYSQL_ADD_FIELD_NULLABLE("cost_type", "i", costType, false);
        MYSQL_ADD_FIELD_NULLABLE("category_name", "s", categoryName, false);
        MYSQL_ADD_FIELD_NULLABLE("pay_mode", "i", payMode, false);
        MYSQL_ADD_FIELD_NULLABLE("sort", "i", sort, false);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }
};

using PtrCarCostCategoryDO = std::shared_ptr<CarCostCategoryDO>;

#endif // TMS_CARCOSTCATEGORYDO_H
