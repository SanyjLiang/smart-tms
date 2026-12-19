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

#include "domain/query/dataselect/CarCostCategoryQuery.h"
#include "domain/query/dataselect/DriverCardQuery.h"
#include "domain/vo/dataselect/DataSelectVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

// 移动端公用数据选择接口，Swagger示例独立构造，不访问数据库。
class DataSelectController : public oatpp::web::server::api::ApiController
{
    // 复用项目既有的登录鉴权处理器和路由注册。
    API_ACCESS_DECLARE(DataSelectController);

private:
    // 读取查询参数并沿用现有校验规则。
    static CarCostCategoryQuery::Wrapper readCarCostCategoryQuery(const QueryParams& params);
    static DriverOilCardQuery::Wrapper readDriverCardQuery(const QueryParams& params);
    // 校验通过后交给Service处理，按结果生成HTTP响应。
    std::shared_ptr<OutgoingResponse> execQueryCarCostCategories(const CarCostCategoryQuery::Wrapper& query);
    std::shared_ptr<OutgoingResponse> execQueryDriverOilCards(const DriverOilCardQuery::Wrapper& query, const PayloadDTO& caller);
    std::shared_ptr<OutgoingResponse> execQueryDriverBankCards(const DriverCardQuery::Wrapper& query, const PayloadDTO& caller);
    // 独立的合成 Swagger 示例，不能用于真实请求的返回值。
    static CarCostCategoryListVO::Wrapper exampleCarCostCategories();
    static DriverOilCardListVO::Wrapper exampleDriverOilCards();
    static DriverBankCardListVO::Wrapper exampleDriverBankCards();

    // 各GET接口的文档信息与请求入口。
public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("data-select.car-cost-category.summary"),
        queryCarCostCategories, CarCostCategoryListVO::Wrapper, ZH_WORDS_GETTER("data-select.tag"),
        API_DEF_QUERY_PARAM_BUILD(CarCostCategoryQuery);

    info->queryParams["costType"].addExample("default", oatpp::Int32(10));
    info->description = ZH_WORDS_GETTER("data-select.car-cost-category.description");
    info->responses.at(Status::CODE_200).addExample("success", exampleCarCostCategories());
        );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/data-selection/query-car-cost-category", queryCarCostCategories, QUERIES(QueryParams, params),
        return execQueryCarCostCategories(readCarCostCategoryQuery(params));
    );

    API_DEF_ENDPOINT_INFO_AUTH(
        // 查询有权访问的指定司机绑定的油卡，不按车辆筛选。
        ZH_WORDS_GETTER("data-select.driver-oil-card.summary"),
        queryDriverOilCards, DriverOilCardListVO::Wrapper, ZH_WORDS_GETTER("data-select.tag"),
        API_DEF_QUERY_PARAM_BUILD(DriverOilCardQuery);
    info->queryParams["driverId"].addExample("default", oatpp::UInt64(1001));
    info->description = ZH_WORDS_GETTER("data-select.driver-oil-card.description");
    info->responses.at(Status::CODE_200).addExample("success", exampleDriverOilCards());
        );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/data-selection/query-oil-card", queryDriverOilCards, QUERIES(QueryParams, params),
        return execQueryDriverOilCards(readDriverCardQuery(params), authObject->getPayload());
    );

    API_DEF_ENDPOINT_INFO_AUTH(
        // 返回有权访问的指定司机的银行卡选项。
        ZH_WORDS_GETTER("data-select.driver-bank-card.summary"),
        queryDriverBankCards, DriverBankCardListVO::Wrapper, ZH_WORDS_GETTER("data-select.tag"),
        API_DEF_QUERY_PARAM_BUILD(DriverCardQuery);
    info->queryParams["driverId"].addExample("default", oatpp::UInt64(1001));
    info->description = ZH_WORDS_GETTER("data-select.driver-bank-card.description");
    info->responses.at(Status::CODE_200).addExample("success", exampleDriverBankCards());
        );
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET, "/app/common/data-selection/query-driver-bank", queryDriverBankCards, QUERIES(QueryParams, params),
        return execQueryDriverBankCards(readDriverCardQuery(params), authObject->getPayload());
    );
};

#include OATPP_CODEGEN_END(ApiController)
