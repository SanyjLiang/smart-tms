/*
 Copyright Zero One Star. All rights reserved.

 @Author: wude
 @Date: 2026/12/02 20:00:00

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
#include "stdafx.h"
#include "VehicleListMapper.h"

VehicleListRow VehicleListMapper::mapper(ResultSet* resultSet) const
{
    VehicleListRow row;
    row.vehicleId = resultSet->getInt64("vehicle_id");
    row.vehicleNumber = resultSet->getString("vehicle_number").c_str();
    row.vehicleType = resultSet->getString("vehicle_type").c_str();
    row.businessMode = resultSet->getInt("business_mode");
    row.ownerType = resultSet->getInt("owner_type");
    row.auditStatus = resultSet->getInt("audit_status");
    row.disabledFlag = resultSet->getInt("disabled_flag");

    row.bracketNo = resultSet->isNull("bracket_no")
        ? ""
        : resultSet->getString("bracket_no").c_str();

    row.driverNames = resultSet->isNull("driver_names")
        ? ""
        : resultSet->getString("driver_names").c_str();

    return row;
}
