#include "stdafx.h"

#include <algorithm>
#include <cctype>
#include <string>

#include "DataSelectionController.h"
#include "service/data_selection/DataSelectionService.h"
#include "service/data_selection/DataSelectService.h"

ShipperJsonVO::Wrapper
DataSelectionController::execQueryShipperPage(
    const ShipperNameQuery::Wrapper& query,
    const PayloadDTO& payload)
{
    /* TODO */
	ShipperJsonVO::Wrapper vo =
        ShipperJsonVO::createShared();

	int64_t enterpriseId = payload.getEnterpriseId();
    if (enterpriseId <= 0)
    {
        vo->init(nullptr, RS_FORBIDDEN);
		return vo;
    }

	DataSelectionService service;
	vo->success(service.listShipperNames(query, enterpriseId));

    return vo;
}

DriverJsonVO::Wrapper DataSelectionController::execQueryDriverPage(
    const DriverNameQuery::Wrapper& query, const PayloadDTO& payload)
{
    DriverJsonVO::Wrapper vo = DriverJsonVO::createShared();

    // invalid enterpriseId, return forbidden
    int64_t enterpriseId = payload.getEnterpriseId();
    if (enterpriseId <= 0)
    {
        vo->init(nullptr, RS_FORBIDDEN);
        return vo;
    }

    DataSelectionService service;
    vo->success(service.listDriverNames(query, enterpriseId));
    return vo;
}

FleetNamePageJsonVO::Wrapper DataSelectionController::execQueryFleetNames(
    const FleetNameQuery::Wrapper& query, const PayloadDTO& payload)
{
    FleetNamePageJsonVO::Wrapper vo = FleetNamePageJsonVO::createShared();

	// invalid enterpriseId, return forbidden
	int64_t enterpriseId = payload.getEnterpriseId();
    if (enterpriseId <= 0)
    {
        vo->init(nullptr, RS_FORBIDDEN);
        return vo;
	}

    DataSelectionService service;
    vo->success(service.listFleetNames(query, enterpriseId));
    return vo;
}

// Supported cost types: 10 cash, 20 oil, 30 ETC, 40 urea.
static bool IsSupportedCostType(const int32_t costType)
{
    return costType == 10 || costType == 20 || costType == 30 || costType == 40;
}

CarCostCategoryListJsonVO::Wrapper DataSelectionController::execQueryCarCostCategories(
    const InTransitCostCategoryQuery::Wrapper& query)
{
    CarCostCategoryListJsonVO::Wrapper vo = CarCostCategoryListJsonVO::createShared();

    // costType is optional; when provided it must be one of the supported cost types.
    if (query->costType && !IsSupportedCostType(query->costType.getValue(0)))
    {
        vo->init(nullptr, RS_PARAMS_INVALID);
        return vo;
    }

    DataSelectionService service;
    vo->success(service.listCarCostCategories(query));
    return vo;
}

/*
 * PUB-12: query the dictionary name list by dictionary key code.
 * The interface was contributed by VerdandiSkuld(Kugelblize).
 */
DictOptionListJsonVO::Wrapper DataSelectionController::execQueryDictOptions(const DictOptionQuery::Wrapper& query)
{
    auto jvo = DictOptionListJsonVO::createShared();

    std::string dictKeyCode;
    std::string keyword;
    if (query)
    {
        if (query->dictKeyCode) dictKeyCode = query->dictKeyCode->c_str();
        if (query->keyword) keyword = query->keyword->c_str();
    }

    if (dictKeyCode.empty())
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    auto rows = DataSelectService().listDictOptions(dictKeyCode, keyword);
    jvo->success(rows);
    return jvo;
}

/*
 * PUB-13: query the direct children of the given area.
 * parentCode is a string in the interface contract and 0 means the top level.
 */
AreaNameListJsonVO::Wrapper DataSelectionController::execQueryAreaChildren(const AreaChildrenQuery::Wrapper& query)
{
    auto jvo = AreaNameListJsonVO::createShared();

    std::string parentCodeText = "0";
    std::string areaName;
    if (query)
    {
        if (query->parentCode) parentCodeText = query->parentCode->c_str();
        if (query->areaName) areaName = query->areaName->c_str();
    }

    // The interface types parentCode as a string, only digits are accepted
    const bool isDigits = !parentCodeText.empty() &&
        std::all_of(parentCodeText.begin(), parentCodeText.end(),
                    [](unsigned char c) { return std::isdigit(c) != 0; });
    if (!isDigits)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    int parentCode = 0;
    try
    {
        parentCode = std::stoi(parentCodeText);
    }
    catch (const std::exception&)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    jvo->success(DataSelectService().listAreaChildren(parentCode, areaName));
    return jvo;
}

/*
 * PUB-22: query the selectable employees of the enterprise in the token.
 * enterpriseId is not a request parameter, it comes from the JWT payload.
 */
EmployeeNameListJsonVO::Wrapper DataSelectionController::execQueryEmployeeNames(
    const EmployeeNameQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto jvo = EmployeeNameListJsonVO::createShared();

    const int64_t enterpriseId = payload.getEnterpriseId();
    if (enterpriseId <= 0)
    {
        jvo->init(nullptr, RS_FORBIDDEN);
        return jvo;
    }

    std::string actualName;
    int64_t departmentId = 0;
    if (query)
    {
        if (query->actualName) actualName = query->actualName->c_str();
        departmentId = query->departmentId.getValue(0);
    }

    jvo->success(DataSelectService().listEmployeeNames(actualName, departmentId, enterpriseId));
    return jvo;
}
