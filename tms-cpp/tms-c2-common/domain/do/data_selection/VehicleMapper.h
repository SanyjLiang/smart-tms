/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:40:29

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
#ifndef _VEHICLE_MAPPER_H_
#define _VEHICLE_MAPPER_H_

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/VehicleDO.h"

class VehicleMapper : public Mapper<PtrVehicleDO>
{
public:
    PtrVehicleDO mapper(ResultSet* resultSet) const override
    {
        PtrVehicleDO vehicleDO = std::make_shared<VehicleDO>();
        vehicleDO->setVehicleId(resultSet->getUInt64("vehicle_id"));
        vehicleDO->setVehicleNumber(resultSet->getString("vehicle_number"));
        vehicleDO->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
        return vehicleDO;
    }
};

#endif
