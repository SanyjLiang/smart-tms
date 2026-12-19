#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/11/30 17:26:00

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
#ifndef _FLEETVEHICLE_MAPPER_
#define _FLEETVEHICLE_MAPPER_

#include "Mapper.h"
#include "../../domain/do/VehicleDO.h"

/**
 * 示例表字段匹配映射-创建智能指针对象
 */
class PtrFleetVehicleMapper : public Mapper<PtrVehicleDO>
{
public:
	PtrVehicleDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<VehicleDO>();
		data->setVehicleNumber(resultSet->isNull("vehicle_number") ? "" :
			resultSet->getString("vehicle_number").asStdString());
		data->setVehicleType(resultSet->isNull("vehicle_type") ? "" :
			resultSet->getString("vehicle_type").asStdString());
		return data;
	}
};

#endif // !_FLEETVEHICLE_MAPPER_