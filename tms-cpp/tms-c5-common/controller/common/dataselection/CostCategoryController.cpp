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
#include "CostCategoryController.h"
#include "service/common/dataselection/CostCategoryService.h"

CostCategoryJsonVO::Wrapper createCostCategoryTestData()
{
    auto vo = CostCategoryJsonVO::createShared();
    auto item = CostCategoryDTO::createShared();
    item->categoryId = 1;
    item->costType = 10;
    item->categoryName = "Cash expense";
    item->payMode = 1;
    item->sort = 10;
    vo->data->push_back(item);
    vo->success(vo->data);
    return vo;
}

CostCategoryJsonVO::Wrapper CostCategoryController::execQueryCostCategory(const CostCategoryQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto vo = CostCategoryJsonVO::createShared();
    if (!query) { vo->init(nullptr, RS_PARAMS_INVALID); return vo; }
    const auto error = query->validate();
    if (!error.empty()) { vo->init(nullptr, RS_PARAMS_INVALID); vo->message = error; return vo; }
    vo->success(CostCategoryService().queryCostCategories(query));
    return vo;
}
