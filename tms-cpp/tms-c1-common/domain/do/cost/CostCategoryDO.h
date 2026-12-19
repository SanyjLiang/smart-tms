#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "../DoInclude.h"
class CostCategoryDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
    MYSQL_SYNTHESIZE(int, costType, CostType);
    MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
    MYSQL_SYNTHESIZE(int, sort, Sort);
public:
    CostCategoryDO() : BaseDO("t_car_cost_category") {
        MYSQL_ADD_FIELD_PK("category_id", "ull", categoryId);
        MYSQL_ADD_FIELD("cost_type", "i", costType);
        MYSQL_ADD_FIELD("category_name", "s", categoryName);
        MYSQL_ADD_FIELD("pay_mode", "i", payMode);
        MYSQL_ADD_FIELD("sort", "i", sort);
    }
};

typedef std::shared_ptr<CostCategoryDO> PtrCostCategoryDO;
