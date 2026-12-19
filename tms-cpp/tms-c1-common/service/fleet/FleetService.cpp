/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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
#include "FleetService.h"
#include "../../dao/fleet/FleetDAO.h"
#include "../../dao/common/EmployeeDAO.h"

FleetPageDTO::Wrapper FleetService::listByEnterprise(const FleetQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto pages = FleetPageDTO::createShared();

    // Normalize pagination
    uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    if (pageIndex == 0) pageIndex = 1;
    if (pageSize == 0) pageSize = 10;
    if (pageSize > 200) pageSize = 200;

    pages->pageIndex = pageIndex;
    pages->pageSize = pageSize;

    std::string enterpriseId = EmployeeDAO().queryEnterpriseId(payload.getId());
    if (enterpriseId.empty()) return pages;

    FleetDAO dao;
    uint64_t total = dao.count(query, enterpriseId);
    if (total == 0) return pages;

    pages->total = static_cast<int64_t>(total);
    pages->calcPages();

    uint64_t offset = (pageIndex - 1) * pageSize;
    for (auto& one : dao.selectWithPage(query, enterpriseId, offset, pageSize))
    {
        auto dto = FleetDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, one,
            fleetId, FleetId, fleetName, FleetName, captainName, CaptainName);
        pages->addData(dto);
    }
    return pages;
}
