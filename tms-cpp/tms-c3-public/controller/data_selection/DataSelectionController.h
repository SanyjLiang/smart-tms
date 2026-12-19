#pragma once

#include "domain/do/DriverBankDO.h"
#include "domain/do/DriverDO.h"
#include "domain/do/DriverEnterpriseDO.h"
#include "domain/do/OilCardEnterpriseDO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/data_selection/DriverNameQuery.h"
#include "domain/query/data_selection/FleetNameQuery.h"
#include "domain/query/data_selection/InTransitCostCategoryQuery.h"
#include "domain/query/data_selection/ShipperNameQuery.h"
#include "domain/query/data_selection/AreaChildrenQuery.h"
#include "domain/query/data_selection/EmployeeNameQuery.h"
#include "domain/vo/data_selection/AreaNameVO.h"
#include "domain/vo/data_selection/DataSelectionVO.h"
#include "domain/query/data_selection/DictOptionQuery.h"
#include "domain/vo/data_selection/DictOptionVO.h"
#include "domain/vo/data_selection/EmployeeNameVO.h"


#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data_selection.tag")

class DataSelectionController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(DataSelectionController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("data_selection.shipper.summary"),
        queryShipperPage,
        ShipperJsonVO::Wrapper,
        API_TAG,
        ShipperNameQuery::addEndpointParams(*info);
        info->description = ZH_WORDS_GETTER("data_selection.shipper.description");
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-shipper",
        queryShipperPage,
        ShipperNameQuery,
        execQueryShipperPage(query, authObject->getPayload())
    );

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("data_selection.driver.summary"),
        queryDriverPage,
        DriverJsonVO::Wrapper,
        API_TAG,
        DriverNameQuery::addEndpointParams(*info);
        info->description = ZH_WORDS_GETTER("data_selection.driver.description");
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-driver",
        queryDriverPage,
        DriverNameQuery,
        execQueryDriverPage(query, authObject->getPayload())
    );

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("data_selection.fleet.summary"),
        queryFleetNames,
        FleetNamePageJsonVO::Wrapper,
        API_TAG,
        FleetNameQuery::addEndpointParams(*info);
        info->description = ZH_WORDS_GETTER("data_selection.fleet.description");
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-fleet",
        queryFleetNames,
        FleetNameQuery,
        execQueryFleetNames(query, authObject->getPayload())
    );

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("data_selection.in_transit_cost_category.summary"),
        queryCarCostCategories,
        CarCostCategoryListJsonVO::Wrapper,
        API_TAG,
        InTransitCostCategoryQuery::addEndpointParams(*info);
        info->description = ZH_WORDS_GETTER("data_selection.in_transit_cost_category.description");
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-car-cost-category",
        queryCarCostCategories,
        InTransitCostCategoryQuery,
        execQueryCarCostCategories(query)
    );

    // PUB-12: query the dictionary name list by dictionary key code
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("data_selection.query_dict_names.summary"),
        queryDictNames,
        DictOptionQuery,
        DictOptionListJsonVO::Wrapper,
        API_TAG
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-dict-name",
        queryDictNames,
        DictOptionQuery,
        execQueryDictOptions(query)
    );

    // PUB-13: query the child area name list of the specified area
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("data_selection.query_area_children.summary"),
        queryAreaChildren,
        AreaChildrenQuery,
        AreaNameListJsonVO::Wrapper,
        API_TAG
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-area",
        queryAreaChildren,
        AreaChildrenQuery,
        execQueryAreaChildren(query)
    );

    // PUB-22: query the employee name list by conditions
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("data_selection.query_employee_names.summary"),
        queryEmployeeNameList,
        EmployeeNameQuery,
        EmployeeNameListJsonVO::Wrapper,
        API_TAG
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/app/common/data-selection/query-employee",
        queryEmployeeNameList,
        EmployeeNameQuery,
        execQueryEmployeeNames(query, authObject->getPayload())
    );

private:
    ShipperJsonVO::Wrapper execQueryShipperPage(const ShipperNameQuery::Wrapper& query, const PayloadDTO& payload);
    DriverJsonVO::Wrapper execQueryDriverPage(const DriverNameQuery::Wrapper& query, const PayloadDTO& payload);
    FleetNamePageJsonVO::Wrapper execQueryFleetNames(const FleetNameQuery::Wrapper& query, const PayloadDTO& payload);
    CarCostCategoryListJsonVO::Wrapper execQueryCarCostCategories(const InTransitCostCategoryQuery::Wrapper& query);
    DictOptionListJsonVO::Wrapper execQueryDictOptions(const DictOptionQuery::Wrapper& query);
    AreaNameListJsonVO::Wrapper execQueryAreaChildren(const AreaChildrenQuery::Wrapper& query);
    EmployeeNameListJsonVO::Wrapper execQueryEmployeeNames(const EmployeeNameQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)
