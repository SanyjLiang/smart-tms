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
#include "FleetListController.h"
#include "service/selection/FleetListService.h"

#include <charconv>
#include <cstdint>
#include <unordered_set>

namespace {
template<class Integer>
bool isPositiveInteger(const std::string& value)
{
    Integer parsed = 0;
    const auto end = value.data() + value.size();
    const auto result = std::from_chars(value.data(), end, parsed);
    return result.ec == std::errc{} && result.ptr == end && parsed > 0;
}
}

void FleetListController::validateQueryParams(const QueryParams& params)
{
    std::unordered_set<std::string> seen;
    for (const auto& param : params.getAll())
    {
        const auto name = param.first.toString();
        const auto value = param.second.getMemoryHandle();
        const bool known = !(name != "pageIndex" && name != "pageSize" && name != "fleetName");
        OATPP_ASSERT_HTTP(known && seen.insert(name).second && value,
            Status::CODE_400, ZH_WORDS_GETTER("selection.error.query-parameter"));
        if (name == "pageIndex" || name == "pageSize")
        {
            OATPP_ASSERT_HTTP(isPositiveInteger<uint64_t>(*value),
                Status::CODE_400, ZH_WORDS_GETTER("selection.error.pagination"));
        }
    }
}

FleetPageJsonVO::Wrapper FleetListController::createExample(const FleetQuery::Wrapper& query)
{
    const auto fleetName = ZH_WORDS_GETTER("selection.example.fleet-name");
    const auto captainName = ZH_WORDS_GETTER("selection.example.captain-name");
    const auto keyword = query->fleetName.getValue("");
    const bool matches = fleetName.find(keyword) != std::string::npos ||
        captainName.find(keyword) != std::string::npos;

    auto rows = oatpp::List<FleetDTO::Wrapper>::createShared();
    if (matches && query->pageIndex == 1)
    {
        auto row = FleetDTO::createShared();
        row->fleetId = 3001ULL;
        row->fleetName = fleetName;
        row->captainName = captainName;
        rows->push_back(row);
    }

    const v_int64 count = matches ? 1 : 0;
    auto page = FleetPageDTO::createShared();
    page->initAll(query->pageIndex, query->pageSize, count, count, rows);
    auto response = FleetPageJsonVO::createShared();
    response->success(page);
    return response;
}

FleetPageJsonVO::Wrapper FleetListController::execQueryList(const FleetQuery::Wrapper& query, int64_t enterpriseId)
{
    FleetListService service;
    auto response = FleetPageJsonVO::createShared();
    response->success(service.listAll(query, enterpriseId));
    return response;
}
