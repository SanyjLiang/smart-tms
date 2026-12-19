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
#ifndef _DRIVER_NAME_SERVICE_
#define _DRIVER_NAME_SERVICE_

#include "domain/dto/selection/DriverNameDTO.h"
#include "domain/query/selection/DriverNameQuery.h"
#include <cstdint>

/**
 * Business service for paginated driver name selection.
 */
class DriverNameService
{
public:
	// Query paginated active and approved drivers scoped to the caller's enterprise.
	DriverNamePageDTO::Wrapper listNamePage(std::uint64_t enterpriseId, const DriverNameQuery::Wrapper& query);
};

#endif // !_DRIVER_NAME_SERVICE_
