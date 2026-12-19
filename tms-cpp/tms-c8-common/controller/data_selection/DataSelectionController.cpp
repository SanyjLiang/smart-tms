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
#include "stdafx.h"
#include "DataSelectionController.h"
#include "service/data_selection/AreaService.h"
#include "service/data_selection/ShipperService.h"
#include "service/data_selection/DriverService.h"
#include "service/data_selection/VehicleService.h"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <string>
#include <stdexcept>
#include "service/data_selection/DataSelectionService.h"
#include <exception>
#include <iostream>
#include "URIUtil.h"

namespace
{
uint64_t readPositiveNumber(const std::string& value, uint64_t max, const char* message)
{
    uint64_t number = 0;
    const auto end = value.data() + value.size();
    const auto parsed = std::from_chars(value.data(), end, number);
    OATPP_ASSERT_HTTP(parsed.ec == std::errc{} && parsed.ptr == end &&
        number >= 1 && number <= max, Status::CODE_400, message);
    return number;
}

std::string readPickerQuery(const QueryParams& params, PageQuery& query, const char* keywordName)
{
    std::string keyword;
    for (const auto& param : params.getAll())
    {
        const auto key = param.first.toString();
        const auto raw = param.second.getMemoryHandle().get();
        if (key == "pageIndex")
        {
            query.pageIndex = readPositiveNumber(URIUtil::urlDecode(*raw), 1000000000, "invalid pageIndex");
        }
        else if (key == "pageSize")
        {
            query.pageSize = readPositiveNumber(URIUtil::urlDecode(*raw), 100, "invalid pageSize");
        }
        else if (key == keywordName)
        {
            keyword = URIUtil::urlDecode(*raw);
            const auto length = std::count_if(keyword.begin(), keyword.end(),
                [](unsigned char c) { return (c & 0xc0) != 0x80; });
            OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400,
                "search keyword must be at most 200 characters");
        }
    }
    return keyword;
}
}

AreaJsonVO::Wrapper DataSelectionController::execQueryAreaChildren(const AreaQuery::Wrapper& query)
{
    const std::string areaName = query->areaName.getValue("");
    const auto length = std::count_if(areaName.begin(), areaName.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    return AreaService().queryAreaChildren(query);
}

ShipperJsonVO::Wrapper DataSelectionController::execQueryShipperPage(
    const ShipperQuery::Wrapper& query, const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");

    const std::string keyword = query->consignor.getValue("");
    const auto length = std::count_if(keyword.begin(), keyword.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    return ShipperService().queryShipperPage(query, enterpriseId);
}


DriverJsonVO::Wrapper DataSelectionController::execQueryDriverPage(
    const DriverQuery::Wrapper& query, const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");

    const std::string driverName = query->driverName.getValue("");
    const auto length = std::count_if(driverName.begin(), driverName.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    const std::string telephone = query->telephone.getValue("");
    const auto telLength = std::count_if(telephone.begin(), telephone.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(telLength <= 200, Status::CODE_400, "telephone condition must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    return DriverService().queryDriverPage(query, enterpriseId);
}


VehicleJsonVO::Wrapper DataSelectionController::execQueryVehiclePage(
    const VehicleQuery::Wrapper& query, const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");

    const std::string vehicleNumber = query->vehicleNumber.getValue("");
    const auto length = std::count_if(vehicleNumber.begin(), vehicleNumber.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    return VehicleService().queryVehiclePage(query, enterpriseId);
}

TrailerNamePageJsonVO::Wrapper DataSelectionController::execTrailerNames(
    const QueryParams& params, const PayloadDTO& payload)
{
    auto query = TrailerNameQuery::createShared();
    query->bracketNo = readPickerQuery(params, *query.get(), "bracketNo");
    if (const auto rawVehicleId = params.get("vehicleId"))
    {
        const auto value = URIUtil::urlDecode(*rawVehicleId);
        const auto vehicleId = readPositiveNumber(value, UINT64_MAX, "invalid vehicleId");
        query->vehicleId = vehicleId;
    }

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403,
        "enterprise is required");

    try
    {
        auto page = DataSelectionService().listTrailerNames(query, enterpriseId);
        auto result = TrailerNamePageJsonVO::createShared();
        result->init(page, ResultStatus("success"));
        return result;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Trailer name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "trailer name query failed");
    }
}

FleetNamePageJsonVO::Wrapper DataSelectionController::execFleetNames(
    const QueryParams& params, const PayloadDTO& payload)
{
    auto query = FleetNameQuery::createShared();
    query->fleetName = readPickerQuery(params, *query.get(), "fleetName");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403,
        "enterprise is required");

    try
    {
        auto page = DataSelectionService().listFleetNames(query, enterpriseId);
        auto result = FleetNamePageJsonVO::createShared();
        result->init(page, ResultStatus("success"));
        return result;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Fleet name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "fleet name query failed");
    }
}

CarCostCategoryListJsonVO::Wrapper DataSelectionController::execQueryCarCostCategories(
    const CarCostCategoryQuery::Wrapper& query)
{
    try
    {
        auto rows = DataSelectionService().listCarCostCategories(query);
        auto result = CarCostCategoryListJsonVO::createShared();
        result->success(rows);
        return result;
    }
    catch (const std::invalid_argument& error)
    {
        // Validation and business rule errors are reported with the reason
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, error.what());
    }
    catch (const std::exception& error)
    {
        std::cerr << "Cost category query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "cost category query failed");
    }
}

DictNameListJsonVO::Wrapper DataSelectionController::execQueryDictNames(const DictNameQuery::Wrapper& query)
{
    OATPP_ASSERT_HTTP(query, Status::CODE_400, "query is required");

    try
    {
        auto rows = DataSelectionService().listDictNames(query);
        auto result = DictNameListJsonVO::createShared();
        result->success(rows);
        return result;
    }
    catch (const std::invalid_argument& error)
    {
        // Validation and business rule errors are reported with the reason
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, error.what());
    }
    catch (const std::exception& error)
    {
        std::cerr << "Dictionary name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "dictionary name query failed");
    }
}
