/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
 @Date: 2026/11/28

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
#include "stdafx.h"
#include "CostCategoryService.h"
#include "dao/common/dataselection/CarCostCategoryDAO.h"

oatpp::List<CostCategoryDTO::Wrapper> CostCategoryService::queryCostCategories(const CostCategoryQuery::Wrapper& query)
{
    auto result = oatpp::List<CostCategoryDTO::Wrapper>::createShared();
    if (!query)
        return result;
    for (auto& item : CarCostCategoryDAO().queryByCondition(query))
    {
        auto dto = CostCategoryDTO::createShared();
        dto->categoryId = item->getCategoryId();
        dto->costType = item->getCostType();
        dto->categoryName = item->getCategoryName();
        dto->payMode = item->getPayMode() ? 1 : 0;
        dto->sort = item->getSort();
        result->push_back(dto);
    }
    return result;
}
