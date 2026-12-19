#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 12:30:00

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
#ifndef _VEHICLE_VO_H_
#define _VEHICLE_VO_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One vehicle item of the vehicle selector: ID and number.
 * Maps to t_vehicle.vehicle_id and t_vehicle.vehicle_number.
 */
class VehicleVO : public oatpp::DTO
{
	DTO_INIT(VehicleVO, DTO);

	// Vehicle ID
	API_DTO_FIELD_REQUIRE(UInt64, vehicleId, ZH_WORDS_GETTER("data-selection.field.vehicleId"), true);
	// Vehicle number
	API_DTO_FIELD_REQUIRE(String, vehicleNumber, ZH_WORDS_GETTER("data-selection.field.vehicleNumber"), true);

public:
	VehicleVO()
	{
		vehicleId = 3001;
		vehicleNumber = "JING-A12345";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_VEHICLE_VO_H_
