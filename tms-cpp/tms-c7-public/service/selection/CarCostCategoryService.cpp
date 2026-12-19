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
#include "stdafx.h"
#include "CarCostCategoryService.h"
#include "dao/selection/CarCostCategoryDAO.h"

oatpp::List<CarCostCategoryDTO::Wrapper> CarCostCategoryService::listAll(
    const std::string& keywords, int32_t costType, int32_t payMode)
{
    CarCostCategoryDAO dao;
    auto result = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();
    for (const auto& row : dao.selectAll(keywords, costType, payMode))
    {
        auto dto = CarCostCategoryDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row,
            categoryId, CategoryId, costType, CostType,
            categoryName, CategoryName, payMode, PayMode, sort, Sort);
        result->push_back(dto);
    }
    return result;
}
