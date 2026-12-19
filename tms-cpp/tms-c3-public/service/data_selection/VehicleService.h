/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/19 20:40:00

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
#include "domain/query/data_selection/VehicleQuery.h"
#include "domain/dto/data_selection/VehicleDTO.h"

// 车辆名称列表的下拉数据
class VehicleService
{
public:
	// 登录企业的下拉选项，enterpriseId 从 Token 里取
	VehicleNamePageDTO::Wrapper listNameAll(const VehicleQuery::Wrapper& query, int64_t enterpriseId);
};

#endif // !_VEHICLE_SERVICE_
