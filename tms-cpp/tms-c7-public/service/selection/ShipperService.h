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
#ifndef _SHIPPER_SERVICE_
#define _SHIPPER_SERVICE_

#include "domain/dto/selection/ShipperNameDTO.h"
#include "domain/query/selection/ShipperNameQuery.h"
#include <cstdint>

/**
 * Business service for paginated shipper name selection.
 */
class ShipperService
{
public:
	// Query paginated enabled shippers scoped to the caller's enterprise.
	ShipperNamePageDTO::Wrapper listNamePage(std::uint64_t enterpriseId, const ShipperNameQuery::Wrapper& query);
};

#endif // !_SHIPPER_SERVICE_
