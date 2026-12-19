#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/12/02 10:00:00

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
#ifndef _VEHICLE_SERVICE_
#define _VEHICLE_SERVICE_
#include <cstdint>
#include "domain/vo/zhufu/GetVehicleListVO.h"
#include "domain/vo/zhufu/GetVehicleDetailVO.h"
#include "domain/query/zhufu/GetVehicleListQuery.h"

/**
 * Vehicle business implementation.
 */
class VehicleService
{
public:
	// Query one page of vehicles (list page) of the caller enterprise.
	GetVehicleListPageDTO::Wrapper queryVehicleList(const GetVehicleListQuery::Wrapper& query, uint64_t enterpriseId);
	// Query one vehicle detail by primary key of the caller enterprise.
	GetVehicleDetailDTO::Wrapper queryVehicleDetail(std::int64_t vehicleId, uint64_t enterpriseId);
};
#endif // !_VEHICLE_SERVICE_
