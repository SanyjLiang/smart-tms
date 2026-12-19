#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/24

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
#ifndef TMS_C7_PLATFORM_DRIVER_VEHICLE_DO_H
#define TMS_C7_PLATFORM_DRIVER_VEHICLE_DO_H

#include "../DoInclude.h"
#include <cstdint>

// 司机与车辆的关联记录。同一司机与同一车辆只能关联一次。
class DriverVehicleDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, driverVehicleId, DriverVehicleId);
    MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::int64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    DriverVehicleDO() : BaseDO("t_driver_vehicle")
    {
        MYSQL_ADD_FIELD_PK("driver_vehicle_id", "ll", driverVehicleId);
        MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }

    // 字段取值函数保存了当前对象的地址，因此禁止移动对象。
    DriverVehicleDO(DriverVehicleDO&&) = delete;
    DriverVehicleDO& operator=(DriverVehicleDO&&) = delete;
};

using PtrDriverVehicleDO = std::shared_ptr<DriverVehicleDO>;

#endif
