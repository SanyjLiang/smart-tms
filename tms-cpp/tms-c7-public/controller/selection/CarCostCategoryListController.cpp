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
#include "CarCostCategoryListController.h"
#include "service/selection/CarCostCategoryService.h"

CarCostCategoryJsonVO::Wrapper CarCostCategoryListController::execQueryList(const CarCostCategoryQuery::Wrapper& query)
{
    auto response = CarCostCategoryJsonVO::createShared();
    if (!query || !query->isValid())
    {
        response->setStatus(RS_PARAMS_INVALID);
        return response;
    }

    try
    {
        const std::string keywords = query->keywords ? query->keywords.getValue("") : "";
        const int32_t costType = query->costType ? query->costType.getValue(0) : 0;
        const int32_t payMode = query->payMode ? query->payMode.getValue(0) : 0;
        response->success(CarCostCategoryService().listAll(keywords, costType, payMode));
    }
    catch (const std::exception&)
    {
        response->init(nullptr, RS_SERVER_ERROR);
    }
    return response;
}
