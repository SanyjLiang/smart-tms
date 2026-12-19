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
#include "VehicleListController.h"
#include "service/selection/VehicleListService.h"

#include <charconv>
#include <cstdint>
#include <unordered_set>

namespace {
template<class Integer>
bool parsePositiveInteger(const std::string& value, Integer& parsed)
{
    const auto end = value.data() + value.size();
    const auto result = std::from_chars(value.data(), end, parsed);
    return result.ec == std::errc{} && result.ptr == end && parsed > 0;
}
}

void VehicleListController::validateQueryParams(const QueryParams& params)
{
    std::unordered_set<std::string> seen;
    for (const auto& param : params.getAll())
    {
        const auto name = param.first.toString();
        const auto value = param.second.getMemoryHandle();
        const bool known = name == "pageIndex" || name == "pageSize" || name == "vehicleNumber";
        OATPP_ASSERT_HTTP(known && seen.insert(name).second && value,
            Status::CODE_400, ZH_WORDS_GETTER("selection.error.query-parameter"));
        if (name == "pageIndex" || name == "pageSize")
        {
            uint64_t pageValue = 0;
            OATPP_ASSERT_HTTP(parsePositiveInteger(*value, pageValue),
                Status::CODE_400, ZH_WORDS_GETTER("selection.error.pagination"));
        }
    }
}

VehiclePageJsonVO::Wrapper VehicleListController::createExample(const VehicleQuery::Wrapper& query)
{
    const auto vehicleNumber = ZH_WORDS_GETTER("selection.example.vehicle-number");
    const bool matches = vehicleNumber.find(query->vehicleNumber.getValue("")) != std::string::npos;

    auto rows = oatpp::List<VehicleDTO::Wrapper>::createShared();
    if (matches && query->pageIndex == 1)
    {
        auto row = VehicleDTO::createShared();
        row->vehicleId = 2001ULL;
        row->vehicleNumber = vehicleNumber;
        rows->push_back(row);
    }

    const v_int64 count = matches ? 1 : 0;
    auto page = VehiclePageDTO::createShared();
    page->initAll(query->pageIndex, query->pageSize, count, count, rows);
    auto response = VehiclePageJsonVO::createShared();
    response->success(page);
    return response;
}

VehiclePageJsonVO::Wrapper VehicleListController::execQueryList(
    const VehicleQuery::Wrapper& query, int64_t enterpriseId)
{
    VehicleListService service;
    auto response = VehiclePageJsonVO::createShared();
    response->success(service.listAll(query, enterpriseId));
    return response;
}
