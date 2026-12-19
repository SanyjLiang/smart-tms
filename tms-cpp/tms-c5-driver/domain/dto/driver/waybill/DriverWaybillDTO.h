#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: pipi
 @Date: 2026/11/25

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
#ifndef _DRIVER_WAYBILL_DTO_
#define _DRIVER_WAYBILL_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Waybill card data transfer object of the driver side list.
 *
 * Every field below is read only: the card of the mobile page shows the
 * waybill number, the status, the shipper, the vehicle, the driver and
 * the loading and unloading address, the operations of the card are
 * driven by waybillStatus.
 *
 * waybillId is a decimal string, because a bigint primary key can not
 * be held by the number type of the mobile client.
 */
class DriverWaybillDTO : public oatpp::DTO
{
	DTO_INIT(DriverWaybillDTO, DTO);
	// Waybill primary key, mapped from t_waybill.waybill_id
	DTO_FIELD(String, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillId");
		info->required = true;
	}
	// Waybill number, mapped from t_waybill.waybill_number
	DTO_FIELD(String, waybillNumber);
	DTO_FIELD_INFO(waybillNumber) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillNumber");
		info->required = true;
	}
	// Waybill status, mapped from t_waybill.waybill_status
	DTO_FIELD(Int32, waybillStatus);
	DTO_FIELD_INFO(waybillStatus) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.waybillStatus");
		info->required = true;
	}
	// Waybill status name, computed from the waybillStatus column
	DTO_FIELD(String, statusName);
	DTO_FIELD_INFO(statusName) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.statusName");
		info->required = true;
	}
	// Shipper name, mapped from t_shipper.consignor through t_order
	DTO_FIELD(String, shipperName);
	DTO_FIELD_INFO(shipperName) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.shipperName");
		info->required = false;
	}
	// Driver name, mapped from t_driver.driver_name
	DTO_FIELD(String, driverName);
	DTO_FIELD_INFO(driverName) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.driverName");
		info->required = false;
	}
	// Driver phone, mapped from t_driver.telephone
	DTO_FIELD(String, driverPhone);
	DTO_FIELD_INFO(driverPhone) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.driverPhone");
		info->required = false;
	}
	// Vehicle number, mapped from t_vehicle.vehicle_number
	DTO_FIELD(String, vehicleNumber);
	DTO_FIELD_INFO(vehicleNumber) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.vehicleNumber");
		info->required = false;
	}
	// Loading address, read from the loading path node of the waybill
	DTO_FIELD(String, loadAddress);
	DTO_FIELD_INFO(loadAddress) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.loadAddress");
		info->required = false;
	}
	// Unloading address, read from the unloading path node of the waybill
	DTO_FIELD(String, unloadAddress);
	DTO_FIELD_INFO(unloadAddress) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.unloadAddress");
		info->required = false;
	}
	// Payable settlement status, 1 not applied, 2 paid
	DTO_FIELD(Int32, expenseStatus);
	DTO_FIELD_INFO(expenseStatus) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.expenseStatus");
		info->required = false;
	}
	// Payable settlement status name, computed from the expenseStatus column
	DTO_FIELD(String, expenseStatusName);
	DTO_FIELD_INFO(expenseStatusName) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.expenseStatusName");
		info->required = false;
	}
	// Create time of the waybill, format YYYY-MM-DD HH:MM:SS
	DTO_FIELD(String, createTime);
	DTO_FIELD_INFO(createTime) {
		info->description = ZH_WORDS_GETTER("driver-waybill.field.createTime");
		info->required = false;
	}
public:
	// Sample values, they are shown by the Swagger response example
	DriverWaybillDTO() {
		this->waybillId = "2026102201";
		this->waybillNumber = ZH_WORDS_GETTER("driver-waybill.sample.waybill-number");
		this->waybillStatus = 20;
		this->statusName = ZH_WORDS_GETTER("driver-waybill.status.20");
		this->shipperName = ZH_WORDS_GETTER("common.sample.shipper-2");
		this->driverName = ZH_WORDS_GETTER("common.sample.driver-1");
		this->driverPhone = "13600000001";
		this->vehicleNumber = ZH_WORDS_GETTER("common.sample.vehicle-1");
		this->loadAddress = ZH_WORDS_GETTER("common.sample.address-load");
		this->unloadAddress = ZH_WORDS_GETTER("common.sample.address-unload");
		this->expenseStatus = 1;
		this->expenseStatusName = ZH_WORDS_GETTER("driver-waybill.expense-status.1");
		this->createTime = ZH_WORDS_GETTER("driver-waybill.sample.create-time");
	}
};

/**
 * Page data of the driver waybill list.
 */
class DriverWaybillPageDTO : public PageDTO<DriverWaybillDTO::Wrapper>
{
	DTO_INIT(DriverWaybillPageDTO, PageDTO<DriverWaybillDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_WAYBILL_DTO_
