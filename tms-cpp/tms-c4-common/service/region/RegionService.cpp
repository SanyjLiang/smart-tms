/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/12/01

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
#include "RegionService.h"
#include "dao/region/RegionDAO.h"

oatpp::List<RegionNameDTO::Wrapper> RegionService::listChildRegionNames(const RegionQuery::Wrapper& query)
{
    auto result = oatpp::List<RegionNameDTO::Wrapper>::createShared();
    if (!query)
    {
        return result;
    }

    RegionDAO dao;
    auto regions = dao.selectChildrenByParentCode(query->parentCode.getValue("0"), query->areaName.getValue(""));
    for (auto& region : regions)
    {
        auto dto = RegionNameDTO::createShared();
        // The area code is numeric in the table but its consumers treat the id as an opaque value.
        dto->areaCode = std::to_string(region->getAreaCode());
        dto->areaName = region->getAreaName();
        dto->subCount = region->getSubCount();
        result->push_back(dto);
    }
    return result;
}
