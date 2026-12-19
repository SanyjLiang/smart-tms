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
#ifndef _REGION_SERVICE_H_
#define _REGION_SERVICE_H_

#include "domain/query/region/RegionQuery.h"
#include "domain/dto/region/RegionNameDTO.h"

/**
 * Business logic of the region module.
 */
class RegionService
{
public:
    /**
     * Query the name list of the regions that are directly under the queried region.
     * @param query query object that carries the parent region code
     * @return the child region names, an empty list when the parent region has no child
     */
    oatpp::List<RegionNameDTO::Wrapper> listChildRegionNames(const RegionQuery::Wrapper& query);
};

#endif // !_REGION_SERVICE_H_
