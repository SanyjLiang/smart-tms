#pragma once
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
#include "domain/query/selection/CarCostCategoryQuery.h"
#include "domain/vo/selection/CarCostCategoryVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("selection.tag")
class CarCostCategoryListController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CarCostCategoryListController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("selection.category"), queryCarCostCategoryList,
        CarCostCategoryJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(CarCostCategoryQuery);
        info->queryParams["keywords"].required = false;
        info->queryParams["costType"].required = false;
        info->queryParams["payMode"].required = false;
        auto rows = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();
        auto row = CarCostCategoryDTO::createShared();
        row->categoryId = 4001ULL;
        row->costType = 10;
        row->categoryName = ZH_WORDS_GETTER("selection.example.category-name");
        row->payMode = 1;
        row->sort = 10;
        rows->push_back(row);
        auto example = CarCostCategoryJsonVO::createShared();
        example->success(rows);
        info->responses.at(Status::CODE_200).addExample("success", example);
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/data-selection/query-car-cost-category", queryCarCostCategoryList,
        REQUEST(std::shared_ptr<IncomingRequest>, request),
        auto query = CarCostCategoryQuery::createShared();
        if (!query->parseFilters(request->getQueryParameter("keywords"),
                request->getQueryParameter("costType"), request->getQueryParameter("payMode")) ||
            !query->isValid())
        {
            return handleError(Status::CODE_400, ZH_WORDS_GETTER("car-cost-category.invalid-filters"));
        }
        API_HANDLER_RESP_VO(execQueryList(query));
    );
private:
    static CarCostCategoryJsonVO::Wrapper execQueryList(const CarCostCategoryQuery::Wrapper& query);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
