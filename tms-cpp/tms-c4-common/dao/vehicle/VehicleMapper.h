#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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

#include "VehicleDAO.h"

class VehicleMapper final : public Mapper<VehicleNameRow>
{
public:
    VehicleNameRow mapper(sql::ResultSet* result) const override
    {
        auto data = std::make_shared<VehicleDO>();
        data->setVehicleId(result->getInt64("item_id"));
        data->setVehicleNumber(result->getString("vehicle_number").asStdString());
        data->setVehicleType(result->getString("vehicle_type").asStdString());
        data->setOwner(result->getString("owner").asStdString());
        data->setAuditStatus(result->getInt("audit_status"));
        return { data, result->getString("bracket_no").asStdString(),
            result->getString("driver_name").asStdString() };
    }
};
