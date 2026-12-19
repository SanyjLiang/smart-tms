/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:40:29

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
#include "DriverService.h"
#include "dao/data_selection/DriverDAO.h"

DriverJsonVO::Wrapper DriverService::queryDriverPage(const DriverQuery::Wrapper& query, uint64_t enterpriseId)
{
    auto page = DriverPageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    DriverDAO dao;
    page->total = static_cast<v_int64>(dao.count(query, enterpriseId));
    page->calcPages();

    auto doList = dao.selectAll(query, enterpriseId);
    for (auto one : doList)
    {
        auto vo = DriverVO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(vo, one,
            driverId, DriverId,
            driverName, DriverName,
            telephone, Telephone);
        page->addData(vo);
    }

    auto result = DriverJsonVO::createShared();
    result->success(page);
    return result;
}
