#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: locean
 @Date: 2026/11/25 00:00:00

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
#ifndef C4_COMMON_LOCEAN_CAR_COST_CATEGORY_DO_H
#define C4_COMMON_LOCEAN_CAR_COST_CATEGORY_DO_H

#include <cstdint>
#include "../DoInclude.h"

class CarCostCategoryDO : public BaseDO
{
    // 分类主键：对应数据库的有符号 BIGINT，用 64 位整数保存。
    MYSQL_SYNTHESIZE(std::int64_t, categoryId, CategoryId);
    // 费用类型（列表筛选条件）：10 现金、20 油费、30 ETC、40 尿素。
    MYSQL_SYNTHESIZE(std::int32_t, costType, CostType);
    MYSQL_SYNTHESIZE(std::string, categoryName, CategoryName);
    // 支付方式：1 现金、2 油卡、3 ETC 卡；与费用类型是两个不同字段。
    MYSQL_SYNTHESIZE(std::int32_t, payMode, PayMode);
    // 类目排序值。
    MYSQL_SYNTHESIZE(std::int32_t, sort, Sort);
    // 软删除标记：0 表示未删除。
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    CarCostCategoryDO() : BaseDO("t_car_cost_category")
    {
        MYSQL_ADD_FIELD_PK("category_id", "ll", categoryId);
        MYSQL_ADD_FIELD_NULLABLE("cost_type", "i", costType, false);
        MYSQL_ADD_FIELD_NULLABLE("category_name", "s", categoryName, false);
        MYSQL_ADD_FIELD_NULLABLE("pay_mode", "i", payMode, false);
        MYSQL_ADD_FIELD_NULLABLE("sort", "i", sort, false);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }
};

typedef std::shared_ptr<CarCostCategoryDO> PtrCarCostCategoryDO;

#endif // C4_COMMON_LOCEAN_CAR_COST_CATEGORY_DO_H
