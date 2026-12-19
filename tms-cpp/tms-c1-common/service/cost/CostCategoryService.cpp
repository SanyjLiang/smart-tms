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
#include "stdafx.h"
#include "CostCategoryService.h"
#include "../../dao/cost/CostCategoryDAO.h"

oatpp::List<CostCategoryDTO::Wrapper> CostCategoryService::listByCondition(const CostCategoryQuery::Wrapper& query)
{
    auto result = oatpp::List<CostCategoryDTO::Wrapper>::createShared();

    CostCategoryDAO dao;
    for (auto& one : dao.selectByCondition(query))
    {
        auto dto = CostCategoryDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, one,
            categoryId, CategoryId, costType, CostType, categoryName, CategoryName,
            payMode, PayMode, sort, Sort);
        result->push_back(dto);
    }
    return result;
}
