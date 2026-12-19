/*
 Copyright Zero One Star. All rights reserved.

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

#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 一条在途费用类目选项。
class CarCostCategoryDTO : public oatpp::DTO
{
    DTO_INIT(CarCostCategoryDTO, oatpp::DTO);

    // 类目记录 ID 以字符串返回，作为选中值。
    DTO_FIELD(oatpp::Int32, sort);
    DTO_FIELD(oatpp::UInt64, categoryId);
    DTO_FIELD_INFO(categoryId) {
        info->description = ZH_WORDS_GETTER("data-select.field.category_id");
    }

    // 费用类目名称，用于页面展示。
    DTO_FIELD(oatpp::String, categoryName);
    DTO_FIELD_INFO(categoryName) {
        info->description = ZH_WORDS_GETTER("data-select.field.category_name");
    }

    // 用于筛选的费用类型。
    DTO_FIELD(oatpp::Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->description = ZH_WORDS_GETTER("data-select.field.cost_type");
    }

    // 该费用类目对应的支付方式。
    DTO_FIELD(oatpp::Int32, payMode);
    DTO_FIELD_INFO(payMode) {
        info->description = ZH_WORDS_GETTER("data-select.field.pay_mode");
    }
};

#include OATPP_CODEGEN_END(DTO)
