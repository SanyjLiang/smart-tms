/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may obtain a copy of the License at https://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "stdafx.h"
#include "VehicleListService.h"
#include "dao/selection/VehicleListDAO.h"
#include <stdexcept>

VehiclePageDTO::Wrapper VehicleListService::listAll(
    const VehicleQuery::Wrapper& query, int64_t enterpriseId)
{
    const auto pageIndex = query->pageIndex.getValue(1);
    const auto pageSize = query->pageSize.getValue(10);
    if (enterpriseId <= 0 || pageIndex == 0 || pageSize == 0)
        throw std::invalid_argument("Invalid selection scope or pagination");
    VehicleListDAO dao;
    const auto keyword = query->vehicleNumber.getValue("");
    const auto total = dao.count(enterpriseId, keyword);
    const auto pages = total / pageSize + (total % pageSize != 0);
    auto rows = oatpp::List<VehicleDTO::Wrapper>::createShared();
    if (pageIndex <= pages) {
        const auto offset = (pageIndex - 1) * pageSize;
        for (const auto& record : dao.selectAll(enterpriseId, keyword, offset, pageSize)) {
            auto row = VehicleDTO::createShared();
            row->vehicleId = static_cast<v_uint64>(record.vehicleId);
            row->vehicleNumber = record.vehicleNumber;
            rows->push_back(row);
        }
    }
    auto page = VehiclePageDTO::createShared();
    page->initAll(pageIndex, pageSize, static_cast<v_int64>(total), static_cast<v_int64>(pages), rows);
    return page;
}
