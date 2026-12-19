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
#include "BracketListController.h"
#include "service/selection/BracketListService.h"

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

void BracketListController::validateQueryParams(const QueryParams& params)
{
    std::unordered_set<std::string> seen;
    for (const auto& param : params.getAll())
    {
        const auto name = param.first.toString();
        const auto value = param.second.getMemoryHandle();
        const bool known = name == "pageIndex" || name == "pageSize" ||
            name == "bracketNo" || name == "vehicleId";
        OATPP_ASSERT_HTTP(known && seen.insert(name).second && value,
            Status::CODE_400, ZH_WORDS_GETTER("selection.error.query-parameter"));
        if (name == "pageIndex" || name == "pageSize")
        {
            OATPP_ASSERT_HTTP(isPositiveInteger<uint64_t>(*value),
                Status::CODE_400, ZH_WORDS_GETTER("selection.error.pagination"));
        }
        if (name == "vehicleId" && !value->empty())
        {
            OATPP_ASSERT_HTTP(isPositiveInteger<uint64_t>(*value),
                Status::CODE_400, ZH_WORDS_GETTER("selection.error.query-parameter"));
        }
    }
}

BracketPageJsonVO::Wrapper BracketListController::createExample(const BracketQuery::Wrapper& query)
{
    const auto bracketNo = ZH_WORDS_GETTER("selection.example.bracket-no");
    const bool matches = bracketNo.find(query->bracketNo.getValue("")) != std::string::npos;

    auto rows = oatpp::List<BracketDTO::Wrapper>::createShared();
    if (matches && query->pageIndex == 1)
    {
        auto row = BracketDTO::createShared();
        row->bracketId = 1001ULL;
        row->bracketNo = bracketNo;
        row->bracketType = ZH_WORDS_GETTER("selection.example.bracket-type");
        rows->push_back(row);
    }

    const v_int64 count = matches ? 1 : 0;
    auto page = BracketPageDTO::createShared();
    page->initAll(query->pageIndex, query->pageSize, count, count, rows);
    auto response = BracketPageJsonVO::createShared();
    response->success(page);
    return response;
}

BracketPageJsonVO::Wrapper BracketListController::execQueryList(const BracketQuery::Wrapper& query, int64_t enterpriseId)
{
    BracketListService service;
    auto response = BracketPageJsonVO::createShared();
    response->success(service.listAll(query, enterpriseId));
    return response;
}
