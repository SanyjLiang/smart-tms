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
#include "FleetListService.h"
#include "dao/selection/FleetListDAO.h"
#include <stdexcept>

FleetPageDTO::Wrapper FleetListService::listAll(const FleetQuery::Wrapper& query, int64_t enterpriseId)
{
    const auto pageIndex = query->pageIndex.getValue(1);
    const auto pageSize = query->pageSize.getValue(10);
    if (enterpriseId <= 0 || pageIndex == 0 || pageSize == 0)
    {
        throw std::invalid_argument("Invalid selection scope or pagination.");
    }

    const auto keyword = query->fleetName.getValue("");
    FleetListDAO dao;
    const auto total = dao.count(enterpriseId, keyword);
    const auto pages = total / pageSize + (total % pageSize != 0);
    auto rows = oatpp::List<FleetDTO::Wrapper>::createShared();
    if (pageIndex <= pages)
    {
        const auto offset = (pageIndex - 1) * pageSize;
        for (const auto& record : dao.selectAll(enterpriseId, keyword, offset, pageSize))
        {
            auto row = FleetDTO::createShared();
            row->fleetId = static_cast<v_uint64>(record->getFleetId());
            row->fleetName = record->getFleetName();
            if (const auto value = record->getCaptainNamePtr())
            {
                row->captainName = *value;
            }
            rows->push_back(row);
        }
    }

    auto page = FleetPageDTO::createShared();
    page->initAll(pageIndex, pageSize, static_cast<v_int64>(total), static_cast<v_int64>(pages), rows);
    return page;
}
