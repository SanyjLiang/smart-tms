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
#include "VehicleService.h"
#include "dao/vehicle/VehicleDAO.h"
#include "Macros.h"
#include "DbInit.h"
#include <stdexcept>

VehiclePageDTO::Wrapper VehicleService::listAll(const VehicleQuery::Wrapper& query, std::int64_t userId)
{
    if (!DbInit::getConnPool()) {
        throw std::runtime_error("Database pool is unavailable");
    }
    VehicleDAO dao;
    const auto result = dao.selectWithPage(query, userId);
    auto page = VehiclePageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->total = static_cast<v_int64>(result.total);
    page->calcPages();

    for (const auto& row : result.rows) {
        auto dto = VehicleListDTO::createShared();
        dto->vehicleId = row.vehicle->getVehicleId();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row.vehicle, vehicleNumber, VehicleNumber);
        page->addData(dto);
    }
    return page;
}
