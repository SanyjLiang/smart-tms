#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanglong
 @Date: 2026/11/21 00:40:00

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
#ifndef _VEHICLE_NAME_DTO_
#define _VEHICLE_NAME_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Vehicle name data transfer object, only id and name are exposed
 * to the drop-down component.
 */
class VehicleNameDTO : public oatpp::DTO
{
	DTO_INIT(VehicleNameDTO, DTO);
	// Primary key, mapped from t_vehicle.vehicle_id by the dao layer
	DTO_FIELD(Int64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->description = ZH_WORDS_GETTER("common.field.id");
		info->required = true;
	}
	// Vehicle number, mapped from t_vehicle.vehicle_number by the dao layer
	DTO_FIELD(String, vehicleNumber);
	DTO_FIELD_INFO(vehicleNumber) {
		info->description = ZH_WORDS_GETTER("common.field.name");
		info->required = true;
	}
public:
	// Sample values, they are shown by the Swagger response example
	VehicleNameDTO() {
		this->vehicleId = Int64(1001);
		this->vehicleNumber = ZH_WORDS_GETTER("common.sample.vehicle-1");
	}
};

/**
 * Page data of the vehicle name list.
 */
class VehicleNamePageDTO : public PageDTO<VehicleNameDTO::Wrapper>
{
	DTO_INIT(VehicleNamePageDTO, PageDTO<VehicleNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_VEHICLE_NAME_DTO_
