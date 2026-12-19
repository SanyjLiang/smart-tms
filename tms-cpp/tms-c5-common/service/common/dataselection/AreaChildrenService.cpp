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
#include "AreaChildrenService.h"
#include "dao/common/dataselection/AreaDAO.h"
#include <limits>

oatpp::List<AreaDTO::Wrapper> AreaChildrenService::queryChildren(const AreaChildrenQuery::Wrapper& query)
{
    auto result = oatpp::List<AreaDTO::Wrapper>::createShared();
    if (!query || !query->parentCode)
        return result;
    uint32_t parentCode = 0;
    try
    {
        const auto parsed = std::stoull(query->parentCode.getValue({}));
        if (parsed > std::numeric_limits<uint32_t>::max())
            return result;
        parentCode = static_cast<uint32_t>(parsed);
    }
    catch (...)
    {
        return result;
    }
    const std::string areaName = query->areaName ? query->areaName.getValue({}) : std::string();
    for (auto& item : AreaDAO().queryByParentCode(parentCode, areaName))
    {
        auto dto = AreaDTO::createShared();
        dto->areaCode = std::to_string(item->getAreaCode());
        dto->areaName = item->getAreaName();
        dto->level = item->getDepth();
        dto->parentCode = std::to_string(item->getParentCode());
        dto->subCount = item->getSubCount();
        result->push_back(dto);
    }
    return result;
}
