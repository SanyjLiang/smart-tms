#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/21 13:30:00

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
#ifndef _IN_TRANSIT_COST_ITEM_DTO_
#define _IN_TRANSIT_COST_ITEM_DTO_

#include "../../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * In-transit cost item data transfer object
 */
class InTransitCostItemDTO : public oatpp::DTO
{
    DTO_INIT(InTransitCostItemDTO, DTO);

    // 分类ID
    API_DTO_FIELD_DEFAULT(Int64, categoryId, ZH_WORDS_GETTER("data-selection.field.categoryId"));
    // 分类名称
    API_DTO_FIELD_DEFAULT(String, categoryName, ZH_WORDS_GETTER("data-selection.field.categoryName"));
    // 费用类型
    API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("data-selection.field.costType"));
    // 支付方式
    API_DTO_FIELD_DEFAULT(Int32, payMode, ZH_WORDS_GETTER("data-selection.field.payMode"));
    // 排序
    API_DTO_FIELD_DEFAULT(Int32, sort, ZH_WORDS_GETTER("data-selection.field.sort"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_IN_TRANSIT_COST_ITEM_DTO_