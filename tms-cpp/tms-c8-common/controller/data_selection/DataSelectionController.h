#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 13:40:00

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
#ifndef _DATA_SELECTION_CONTROLLER_H_
#define _DATA_SELECTION_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
using namespace oatpp;
#include "domain/query/data_selection/TrailerNameQuery.h"
#include "domain/query/data_selection/FleetNameQuery.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/query/data_selection/CarCostCategoryQuery.h"
#include "domain/query/data_selection/DictNameQuery.h"
#include "domain/vo/data_selection/TrailerNameVO.h"
#include "domain/vo/data_selection/FleetNameVO.h"
#include "domain/vo/data_selection/CarCostCategoryVO.h"
#include "domain/vo/data_selection/DictNameVO.h"
#include "domain/vo/AreaJsonVO.h"
#include "domain/vo/ShipperJsonVO.h"
#include "domain/vo/DriverJsonVO.h"
#include "domain/vo/VehicleJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

/**
 * Data selection interfaces of the mobile common side.
 * Covers the area, shipper, driver, vehicle, trailer and fleet name lists.
 * Only the interface contract is defined here; the exec methods are implemented
 * in DataSelectionController.cpp and still return stub data.
 */
class DataSelectionController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(DataSelectionController);
public:
    // 1.1 Describe the child area interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.area.summary"),
        queryAreaChildren, AreaJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(AreaQuery);
        info->description = ZH_WORDS_GETTER("data-selection.description");
    );
    // 1.2 Bind the child area interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-area",
        queryAreaChildren,
        AreaQuery,
        execQueryAreaChildren(query)
    );

    // 2.1 Describe the shipper name interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.shipper.summary"),
        queryShipperPage, ShipperJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(ShipperQuery);
        info->description = ZH_WORDS_GETTER("data-selection.description");
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
    );
    // 2.2 Bind the shipper name interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-shipper",
        queryShipperPage,
        ShipperQuery,
        execQueryShipperPage(query, authObject->getPayload())
    );


    // 3.1 Describe the driver name interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.driver.summary"),
        queryDriverPage, DriverJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(DriverQuery);
        info->description = ZH_WORDS_GETTER("data-selection.description");
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
    );
    // 3.2 Bind the driver name interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-driver",
        queryDriverPage,
        DriverQuery,
        execQueryDriverPage(query, authObject->getPayload())
    );
    // 4.1 Describe the vehicle name interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.vehicle.summary"),
        queryVehiclePage, VehicleJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(VehicleQuery);
        info->description = ZH_WORDS_GETTER("data-selection.description");
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
    );
    // 4.2 Bind the vehicle name interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-vehicle",
        queryVehiclePage,
        VehicleQuery,
        execQueryVehiclePage(query, authObject->getPayload())
    );
    // 5.1 Describe the trailer name interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.trailer.summary"),
        queryTrailerNames, TrailerNamePageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(TrailerNameQuery);
        info->description = ZH_WORDS_GETTER("data-selection.trailer.description");
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        info->responses[Status::CODE_200].addExample("default", TrailerNamePageJsonVO::createShared());
    );
    // 5.2 Bind the trailer name interface
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-trailer",
        queryTrailerNames,
        QUERIES(QueryParams, queryParams),
        API_HANDLER_RESP_VO(execTrailerNames(queryParams, authObject->getPayload()));
    );

    // 6.1 Describe the fleet name interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.fleet.summary"),
        queryFleetNames, FleetNamePageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(FleetNameQuery);
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        info->description = ZH_WORDS_GETTER("data-selection.fleet.description");
        info->responses[Status::CODE_200].addExample("default", FleetNamePageJsonVO::createShared());
    );
    // 6.2 Bind the fleet name interface
    API_HANDLER_ENDPOINT_OPTION_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-fleet",
        queryFleetNames,
        QUERIES(QueryParams, queryParams),
        API_HANDLER_RESP_VO(execFleetNames(queryParams, authObject->getPayload()));
    );

    // 7.1 Describe the in-transit cost category interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.car-cost-category.summary"),
        queryCarCostCategories, CarCostCategoryListJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(CarCostCategoryQuery);
        info->description = ZH_WORDS_GETTER("data-selection.description");
        info->queryParams["keywords"].required = false;
        info->queryParams["costType"].required = false;
        info->queryParams["payMode"].required = false;
    );
    // 7.2 Bind the in-transit cost category interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-car-cost-category",
        queryCarCostCategories,
        CarCostCategoryQuery,
        execQueryCarCostCategories(query)
    );

    // 8.1 Describe the dictionary name interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.dict-name.summary"),
        queryDictNames, DictNameListJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(DictNameQuery);
        info->description = ZH_WORDS_GETTER("data-selection.dict-name.description");
        info->queryParams["keyword"].required = false;
    );
    // 8.2 Bind the dictionary name interface
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-dict-name",
        queryDictNames,
        DictNameQuery,
        execQueryDictNames(query)
    );

private:
    // Execute the child area query
    AreaJsonVO::Wrapper execQueryAreaChildren(const AreaQuery::Wrapper& query);
    // Execute the shipper name query
    ShipperJsonVO::Wrapper execQueryShipperPage(const ShipperQuery::Wrapper& query, const PayloadDTO& payload);
    // Execute the driver name query
    DriverJsonVO::Wrapper execQueryDriverPage(const DriverQuery::Wrapper& query, const PayloadDTO& payload);
    // Execute the vehicle name query
    VehicleJsonVO::Wrapper execQueryVehiclePage(const VehicleQuery::Wrapper& query, const PayloadDTO& payload);
    // Execute the trailer name query
    TrailerNamePageJsonVO::Wrapper execTrailerNames(const QueryParams& params, const PayloadDTO& payload);
    // Execute the fleet name query
    FleetNamePageJsonVO::Wrapper execFleetNames(const QueryParams& params, const PayloadDTO& payload);
    // Execute the in-transit cost category query
    CarCostCategoryListJsonVO::Wrapper execQueryCarCostCategories(const CarCostCategoryQuery::Wrapper& query);
    // Execute the dictionary name query
    DictNameListJsonVO::Wrapper execQueryDictNames(const DictNameQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DATA_SELECTION_CONTROLLER_H_
