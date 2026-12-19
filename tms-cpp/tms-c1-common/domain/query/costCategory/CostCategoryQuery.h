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
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "Macros.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// In-transit cost category query model, aligned with the C8 contract
class CostCategoryQuery : public oatpp::DTO {
    DTO_INIT(CostCategoryQuery, DTO);

    // Keyword matched against the category name
    DTO_FIELD(String, keywords);
    DTO_FIELD_INFO(keywords) {
        info->required = false;
        info->description = ZH_WORDS_GETTER("cost.field.keywords");
    }

    // Cost type
    DTO_FIELD(Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->required = false;
        info->description = ZH_WORDS_GETTER("cost.field.cost-type");
    }

    // Payment mode
    DTO_FIELD(Int32, payMode);
    DTO_FIELD_INFO(payMode) {
        info->required = false;
        info->description = ZH_WORDS_GETTER("cost.field.pay-mode");
    }
};

#include OATPP_CODEGEN_END(DTO)
