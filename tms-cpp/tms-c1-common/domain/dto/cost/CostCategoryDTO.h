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
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// In-transit cost category item model, aligned with the C8 contract
class CostCategoryDTO : public oatpp::DTO {
    DTO_INIT(CostCategoryDTO, DTO);

    // Category ID
    DTO_FIELD(UInt64, categoryId);
    DTO_FIELD_INFO(categoryId) { info->description = ZH_WORDS_GETTER("cost.field.category-id"); }

    //费用类型
    DTO_FIELD(Int32, costType);
    DTO_FIELD_INFO(costType) { info->description = ZH_WORDS_GETTER("cost.field.cost-type"); }

    //类别名
    DTO_FIELD(String, categoryName);
    DTO_FIELD_INFO(categoryName) { info->description = ZH_WORDS_GETTER("cost.field.category-name"); }

    //付款方式
    DTO_FIELD(Int32, payMode);
    DTO_FIELD_INFO(payMode) { info->description = ZH_WORDS_GETTER("cost.field.pay-mode"); }

    //排序方式
    DTO_FIELD(Int32, sort);
    DTO_FIELD_INFO(sort) { info->description = ZH_WORDS_GETTER("cost.field.sort"); }
};

#include OATPP_CODEGEN_END(DTO)
