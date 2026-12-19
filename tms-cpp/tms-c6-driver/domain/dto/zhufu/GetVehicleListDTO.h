#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/21 10:00:00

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
#ifndef _GET_VEHICLE_LIST_DTO_
#define _GET_VEHICLE_LIST_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 车辆列表数据传输对象
 */
class GetVehicleListDTO : public oatpp::DTO
{
	DTO_INIT(GetVehicleListDTO, DTO);
	// vehicle id
	DTO_FIELD(Int64, vehicle_id);
	DTO_FIELD_INFO(vehicle_id) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_id");
	}
	// plate number
	DTO_FIELD(String, vehicle_number);
	DTO_FIELD_INFO(vehicle_number) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_number");
	}
	// * trailer plate number (reserved: no column in t_vehicle, join later)
	DTO_FIELD(String, trailer_plate_no);
	DTO_FIELD_INFO(trailer_plate_no) {
		info->description = ZH_WORDS_GETTER("vehicle.field.trailer_plate_no");
	}
	// vehicle type
	DTO_FIELD(String, vehicle_type);
	DTO_FIELD_INFO(vehicle_type) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_type");
	}
	// owner name
	DTO_FIELD(String, owner);
	DTO_FIELD_INFO(owner) {
		info->description = ZH_WORDS_GETTER("vehicle.field.owner");
	}
	// * related driver names (reserved: join t_driver_vehicle later)
	DTO_FIELD(List<String>, drivers);
	DTO_FIELD_INFO(drivers) {
		info->description = ZH_WORDS_GETTER("vehicle.field.drivers");
	}
	// audit status: 1 pending, 2 passed, 3 rejected
	DTO_FIELD(Int32, audit_status);
	DTO_FIELD_INFO(audit_status) {
		info->description = ZH_WORDS_GETTER("vehicle.field.audit_status");
	}
};

/**
 * 车辆列表分页数据传输对象
 */
class GetVehicleListPageDTO : public PageDTO<GetVehicleListDTO::Wrapper>
{
	DTO_INIT(GetVehicleListPageDTO, PageDTO<GetVehicleListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_VEHICLE_LIST_DTO_
