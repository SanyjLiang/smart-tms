/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 10:00:00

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
#ifndef _VEHICLE_MAPPER_
#define _VEHICLE_MAPPER_
#include "Mapper.h"
#include "domain/do/VehicleDO.h"

// 把 t_vehicle 的一行映射成 VehicleDO，只取下拉需要的列
class VehicleMapper : public Mapper<VehicleDO>
{
public:
	VehicleDO mapper(ResultSet* resultSet) const override
	{
		VehicleDO data;
		data.setVehicleId(resultSet->getUInt64("vehicle_id"));
		data.setVehicleNumber(resultSet->getString("vehicle_number"));
		data.setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};

// 同样的映射，返回 shared_ptr
class PtrVehicleMapper : public Mapper<PtrVehicleDO>
{
public:
	PtrVehicleDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<VehicleDO>();
		data->setVehicleId(resultSet->getUInt64("vehicle_id"));
		data->setVehicleNumber(resultSet->getString("vehicle_number"));
		data->setCreateTime(resultSet->getString("create_time"));
		return data;
	}
};

#endif // !_VEHICLE_MAPPER_
