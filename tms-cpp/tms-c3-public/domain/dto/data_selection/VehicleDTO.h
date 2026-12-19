#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/19 20:20:00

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
#ifndef _VEHICLE_DTO_
#define _VEHICLE_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 车辆下拉的一项：id 是选项值，车牌号是显示文本
class VehicleNameDTO : public oatpp::DTO
{
	DTO_INIT(VehicleNameDTO, DTO);
	// t_vehicle.vehicle_id，选项值
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicleId");
	}
	// t_vehicle.vehicle_number，下拉里显示的车牌号
	DTO_FIELD(String, vehicleNumber) = ZH_WORDS_GETTER("vehicle.example.vehicleNumber");
	DTO_FIELD_INFO(vehicleNumber) {
		info->required = true;
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicleNumber");
	}
};

// 下拉选项的分页结果
class VehicleNamePageDTO : public PageDTO<VehicleNameDTO::Wrapper>
{
	DTO_INIT(VehicleNamePageDTO, PageDTO<VehicleNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_VEHICLE_DTO_
