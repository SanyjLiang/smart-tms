#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/12/01 21:25:00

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
#ifndef _AREA_SERVICE_
#define _AREA_SERVICE_

#include "domain/dto/selection/AreaNameDTO.h"
#include "domain/query/selection/AreaChildrenQuery.h"

/**
 * Business service for hierarchical child region name selection.
 */
class AreaService
{
public:
	// List direct child regions under parentCode, or matched hierarchy paths when areaName is provided.
	oatpp::List<AreaNameDTO::Wrapper> listChildren(const AreaChildrenQuery::Wrapper& query);
};

#endif // !_AREA_SERVICE_
