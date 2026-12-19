#pragma once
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
#ifndef _REGION_DAO_H_
#define _REGION_DAO_H_

#include "BaseDAO.h"
#include "domain/do/area/AreaDO.h"

/**
 * Data access object of the area table.
 * Only the query logic of this module is extended here, the write operations come from BaseDAO.
 */
class RegionDAO : public BaseDAO
{
public:
    /**
     * Query the regions that are directly under the given parent region code.
     * @param parentCode parent area code, the value of the "parent_code" column
     * @return the child regions, ordered by area code
     */
    std::list<PtrAreaDO> selectChildrenByParentCode(const std::string& parentCode, const std::string& areaName);
};

#endif // !_REGION_DAO_H_
