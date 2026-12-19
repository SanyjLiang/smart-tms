#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/02/17 16:25:30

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
#ifndef _SAMPLEMENUDO_H_
#define _SAMPLEMENUDO_H_
#include "DoInclude.h"

#include <cstdint>
/**
 * 测试菜单数据库实体
 */
class DriverVehicleDO : public BaseDO
{
	// 司机车辆ID
	MYSQL_SYNTHESIZE(uint64_t, driverVehicleId, DriverVehicleId);
	// 司机ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	DriverVehicleDO() : BaseDO("t_driver_vehicle")
	{
		MYSQL_ADD_FIELD_PK("driver_vehicle_id", "ull", driverVehicleId);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);	
	}
};

// 定义一个菜单实体的智能指针
typedef std::shared_ptr<DriverVehicleDO> PtrDriverVehicleDO;

#endif // !_SAMPLEMENUDO_H_