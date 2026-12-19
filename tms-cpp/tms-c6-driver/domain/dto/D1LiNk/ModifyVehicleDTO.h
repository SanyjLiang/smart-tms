#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/21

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
#ifndef TMS_C6_MODIFY_VEHICLE_DTO_H
#define TMS_C6_MODIFY_VEHICLE_DTO_H

#include "AddVehicleDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Reuse the editable fields and identify the existing vehicle.
class ModifyVehicleDTO : public AddVehicleDTO
{
    DTO_INIT(ModifyVehicleDTO, AddVehicleDTO);

    // Match t_vehicle.vehicle_id (bigint unsigned) so the JSON value is a number.
    API_DTO_FIELD_REQUIRE(oatpp::UInt64, vehicleId, ZH_WORDS_GETTER("vehicle.field.vehicleId"), true);

public:
    static Wrapper createExample()
    {
        auto example = createShared();
        fillExample(*example.get());
        example->vehicleId = 1;
        return example;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // TMS_C6_MODIFY_VEHICLE_DTO_H
