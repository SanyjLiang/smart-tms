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
#ifndef _GET_VEHICLE_DETAIL_DTO_
#define _GET_VEHICLE_DETAIL_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 车辆详情数据传输对象
 */
class GetVehicleDetailDTO : public oatpp::DTO
{
	DTO_INIT(GetVehicleDetailDTO, DTO);

	// ---------- basic info ----------
	DTO_FIELD(Int64, vehicle_id);
	DTO_FIELD_INFO(vehicle_id) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_id");
	}
	// plate number
	DTO_FIELD(String, vehicle_number);
	DTO_FIELD_INFO(vehicle_number) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_number");
	}
	// business mode
	DTO_FIELD(Int32, business_mode);
	DTO_FIELD_INFO(business_mode) {
		info->description = ZH_WORDS_GETTER("vehicle.field.business_mode");
	}
	// audit status
	DTO_FIELD(Int32, audit_status);
	DTO_FIELD_INFO(audit_status) {
		info->description = ZH_WORDS_GETTER("vehicle.field.audit_status");
	}
	// shorthand code
	DTO_FIELD(String, shorthand);
	DTO_FIELD_INFO(shorthand) {
		info->description = ZH_WORDS_GETTER("vehicle.field.shorthand");
	}
	// vehicle audit expire date
	DTO_FIELD(String, vehicle_audit_expire_date);
	DTO_FIELD_INFO(vehicle_audit_expire_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_audit_expire_date");
	}
	// * trailer plate number (reserved: no column in t_vehicle, join later)
	DTO_FIELD(String, trailer_plate_no);
	DTO_FIELD_INFO(trailer_plate_no) {
		info->description = ZH_WORDS_GETTER("vehicle.field.trailer_plate_no");
	}
	// * related drivers (reserved: join t_driver_vehicle later)
	DTO_FIELD(List<String>, drivers);
	DTO_FIELD_INFO(drivers) {
		info->description = ZH_WORDS_GETTER("vehicle.field.drivers");
	}
	// manager id
	DTO_FIELD(Int64, manager_id);
	DTO_FIELD_INFO(manager_id) {
		info->description = ZH_WORDS_GETTER("vehicle.field.manager_id");
	}
	// * manager name (reserved: join employee table later)
	DTO_FIELD(String, manager_name);
	DTO_FIELD_INFO(manager_name) {
		info->description = ZH_WORDS_GETTER("vehicle.field.manager_name");
	}
	// brand model
	DTO_FIELD(String, model);
	DTO_FIELD_INFO(model) {
		info->description = ZH_WORDS_GETTER("vehicle.field.model");
	}
	// engine number
	DTO_FIELD(String, engine_number);
	DTO_FIELD_INFO(engine_number) {
		info->description = ZH_WORDS_GETTER("vehicle.field.engine_number");
	}
	// registration certificate number
	DTO_FIELD(String, vehicle_registration_certificate_no);
	DTO_FIELD_INFO(vehicle_registration_certificate_no) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_registration_certificate_no");
	}
	// creator name
	DTO_FIELD(String, create_user_name);
	DTO_FIELD_INFO(create_user_name) {
		info->description = ZH_WORDS_GETTER("vehicle.field.create_user_name");
	}
	// create  time
	DTO_FIELD(String, create_time);
	DTO_FIELD_INFO(create_time) {
		info->description = ZH_WORDS_GETTER("vehicle.field.create_time");
	}
	// remark
	DTO_FIELD(String, remark);
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("vehicle.field.remark");
	}

	// ---------- driving license ----------
	// plate color code
	DTO_FIELD(Int32, vehicle_plate_color_code);
	DTO_FIELD_INFO(vehicle_plate_color_code) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_plate_color_code");
	}
	// vehicle type
	DTO_FIELD(String, vehicle_type);
	DTO_FIELD_INFO(vehicle_type) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_type");
	}
	// vin
	DTO_FIELD(String, vin);
	DTO_FIELD_INFO(vin) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vin");
	}
	// owner name
	DTO_FIELD(String, owner);
	DTO_FIELD_INFO(owner) {
		info->description = ZH_WORDS_GETTER("vehicle.field.owner");
	}
	// nature of use
	DTO_FIELD(String, nature);
	DTO_FIELD_INFO(nature) {
		info->description = ZH_WORDS_GETTER("vehicle.field.nature");
	}
	// issuing organizations
	DTO_FIELD(String, issuing_organizations);
	DTO_FIELD_INFO(issuing_organizations) {
		info->description = ZH_WORDS_GETTER("vehicle.field.issuing_organizations");
	}
	// register date
	DTO_FIELD(String, register_date);
	DTO_FIELD_INFO(register_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.register_date");
	}
	// issue date
	DTO_FIELD(String, issue_date);
	DTO_FIELD_INFO(issue_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.issue_date");
	}
	// gross mass
	DTO_FIELD(String, gross_mass);
	DTO_FIELD_INFO(gross_mass) {
		info->description = ZH_WORDS_GETTER("vehicle.field.gross_mass");
	}
	// vehicle tonnage
	DTO_FIELD(String, vehicle_tonnage);
	DTO_FIELD_INFO(vehicle_tonnage) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_tonnage");
	}
	// gabarite
	DTO_FIELD(String, gabarite);
	DTO_FIELD_INFO(gabarite) {
		info->description = ZH_WORDS_GETTER("vehicle.field.gabarite");
	}
	// energy type
	DTO_FIELD(String, vehicle_energy_type);
	DTO_FIELD_INFO(vehicle_energy_type) {
		info->description = ZH_WORDS_GETTER("vehicle.field.vehicle_energy_type");
	}
	// driving license attachment
	DTO_FIELD(String, driving_license_attachment);
	DTO_FIELD_INFO(driving_license_attachment) {
		info->description = ZH_WORDS_GETTER("vehicle.field.driving_license_attachment");
	}
	// driving license copy attachment
	DTO_FIELD(String, driving_license_ectype_attachment);
	DTO_FIELD_INFO(driving_license_ectype_attachment) {
		info->description = ZH_WORDS_GETTER("vehicle.field.driving_license_ectype_attachment");
	}

	// ---------- road transport certificate ----------
	// road transport certificate number
	DTO_FIELD(String, road_transport_certificate_number);
	DTO_FIELD_INFO(road_transport_certificate_number) {
		info->description = ZH_WORDS_GETTER("vehicle.field.road_transport_certificate_number");
	}
	// road transport business license number
	DTO_FIELD(String, road_transport_business_license_number);
	DTO_FIELD_INFO(road_transport_business_license_number) {
		info->description = ZH_WORDS_GETTER("vehicle.field.road_transport_business_license_number");
	}
	// certificate start date
	DTO_FIELD(String, road_transport_certificate_start_date);
	DTO_FIELD_INFO(road_transport_certificate_start_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.road_transport_certificate_start_date");
	}
	// certificate expire date
	DTO_FIELD(String, road_transport_certificate_expire_date);
	DTO_FIELD_INFO(road_transport_certificate_expire_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.road_transport_certificate_expire_date");
	}
	// * certificate attachment (db column is utf16le, verify before use)
	DTO_FIELD(String, road_transport_certificate_attachment);
	DTO_FIELD_INFO(road_transport_certificate_attachment) {
		info->description = ZH_WORDS_GETTER("vehicle.field.road_transport_certificate_attachment");
	}

	// ---------- attached enterprise ----------
	// attached enterprise expire date
	DTO_FIELD(String, rely_enterprise_expire_date);
	DTO_FIELD_INFO(rely_enterprise_expire_date) {
		info->description = ZH_WORDS_GETTER("vehicle.field.rely_enterprise_expire_date");
	}
	// attached enterprise agreement attachment
	DTO_FIELD(String, rely_enterprise_attachment);
	DTO_FIELD_INFO(rely_enterprise_attachment) {
		info->description = ZH_WORDS_GETTER("vehicle.field.rely_enterprise_attachment");
	}

	// ---------- vehicle owner ----------
	// receive user name
	DTO_FIELD(String, receive_user_name);
	DTO_FIELD_INFO(receive_user_name) {
		info->description = ZH_WORDS_GETTER("vehicle.field.receive_user_name");
	}
	// receive bank name
	DTO_FIELD(String, receive_bank_name);
	DTO_FIELD_INFO(receive_bank_name) {
		info->description = ZH_WORDS_GETTER("vehicle.field.receive_bank_name");
	}
	// receive bank number
	DTO_FIELD(String, receive_bank_no);
	DTO_FIELD_INFO(receive_bank_no) {
		info->description = ZH_WORDS_GETTER("vehicle.field.receive_bank_no");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GET_VEHICLE_DETAIL_DTO_
