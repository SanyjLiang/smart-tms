/*
 Copyright Zero One Star. All rights reserved.

 @Author: T
 @Date: 2026/11/28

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
#include "DriverNameService.h"
#include "service/ServiceSupport.h"
#include "dao/driver/DriverDAO.h"

DriverNamePageDTO::Wrapper DriverNameService::queryPage(const DriverNameQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto page = DriverNamePageDTO::createShared();
    service_support::ActorContext actor;
    if (!query || !service_support::resolveActor(payload, actor))
        return page;
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    DriverDAO dao;
    page->total = dao.countPage(query, actor.enterpriseId);
    if (page->total.getValue(0) > 0)
    {
        for (auto& item : dao.selectPage(query, actor.enterpriseId))
        {
            auto dto = DriverNameDTO::createShared();
            dto->driverId = item->getDriverId();
            dto->driverName = item->getDriverName();
            dto->telephone = item->getTelephone();
            page->addData(dto);
        }
    }
    page->calcPages();
    return page;
}
