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
#ifndef _IN_TRANSIT_COST_ITEM_LIST_VO_
#define _IN_TRANSIT_COST_ITEM_LIST_VO_

#include "domain/vo/BaseJsonVO.h" 

#include "../../../GlobalInclude.h"
#include "../../../dto/DuckGraham/data-select/InTransitCostItemDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * In-transit cost item list response object
 */
class InTransitCostItemListVO : public JsonVO<List<InTransitCostItemDTO::Wrapper>>
{
    DTO_INIT(
        InTransitCostItemListVO,
        JsonVO<List<InTransitCostItemDTO::Wrapper>>
    );

public:
    /*InTransitCostItemListVO()
    {
        this->data = {};

        auto item = InTransitCostItemDTO::createShared();

        item->categoryId = 1;
        item->categoryName = ZH_WORDS_GETTER("data-select.sample.categoryName");
        item->costType = 10;
        item->payMode = 1;
        item->sort = 1;

        this->data->push_back(item);
    }*/
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_IN_TRANSIT_COST_ITEM_LIST_VO_