#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c1-platform waybill group
 @Date: 2026/11/21 20:05:00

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

#ifndef _WAYBILLLISTDTO_H_
#define _WAYBILLLISTDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One row of the waybill list.
 * The field set is aligned with the c8 branch so that both platforms
 * expose exactly the same response contract.
 */
class WaybillListDTO : public oatpp::DTO
{
	DTO_INIT(WaybillListDTO, DTO);

	// Waybill id
	API_DTO_FIELD_DEFAULT(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Waybill number
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
	// Waybill status (10 waiting, 20 transporting, 30 finished, 50 cancelled)
	API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
	// Audit status
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("waybill.field.auditStatus"));
	// Order id
	API_DTO_FIELD_DEFAULT(Int64, orderId, ZH_WORDS_GETTER("waybill.field.orderId"));
	// Shipper id
	API_DTO_FIELD_DEFAULT(Int64, shipperId, ZH_WORDS_GETTER("waybill.field.shipperId"));
	// Shipper name, from t_shipper
	API_DTO_FIELD_DEFAULT(String, shipperName, ZH_WORDS_GETTER("waybill.field.shipperName"));
	// Enterprise id
	API_DTO_FIELD_DEFAULT(Int64, enterpriseId, ZH_WORDS_GETTER("waybill.field.enterpriseId"));
	// Order type
	API_DTO_FIELD_DEFAULT(Int32, orderType, ZH_WORDS_GETTER("waybill.field.orderType"));
	// Driver id
	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("waybill.field.driverId"));
	// Driver name, from t_driver
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("waybill.field.driverName"));
	// Driver telephone, from t_driver
	API_DTO_FIELD_DEFAULT(String, driverTelephone, ZH_WORDS_GETTER("waybill.field.driverTelephone"));
	// Vehicle id
	API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("waybill.field.vehicleId"));
	// Vehicle number, from t_vehicle
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("waybill.field.vehicleNumber"));
	// Fleet id
	API_DTO_FIELD_DEFAULT(Int64, fleetId, ZH_WORDS_GETTER("waybill.field.fleetId"));
	// Fleet name, from t_fleet
	API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("waybill.field.fleetName"));
	// Total received amount
	API_DTO_FIELD_DEFAULT(Float64, receiveAmount, ZH_WORDS_GETTER("waybill.field.receiveAmount"));
	// Total payable amount
	API_DTO_FIELD_DEFAULT(Float64, payableAmount, ZH_WORDS_GETTER("waybill.field.payableAmount"));
	// Salary amount of the driver
	API_DTO_FIELD_DEFAULT(Float64, salaryAmount, ZH_WORDS_GETTER("waybill.field.salaryAmount"));
	// Vehicle cost amount
	API_DTO_FIELD_DEFAULT(Float64, carCostAmount, ZH_WORDS_GETTER("waybill.field.carCostAmount"));
	// Already paid amount
	API_DTO_FIELD_DEFAULT(Float64, paidAmount, ZH_WORDS_GETTER("waybill.field.paidAmount"));
	// Profit amount
	API_DTO_FIELD_DEFAULT(Float64, profitAmount, ZH_WORDS_GETTER("waybill.field.profitAmount"));
	// Pay status
	API_DTO_FIELD_DEFAULT(Int32, payStatus, ZH_WORDS_GETTER("waybill.field.payStatus"));
	// Settle type
	API_DTO_FIELD_DEFAULT(Int32, settleType, ZH_WORDS_GETTER("waybill.field.settleType"));
	// Settle mode
	API_DTO_FIELD_DEFAULT(Int32, settleMode, ZH_WORDS_GETTER("waybill.field.settleMode"));
	// Route name
	API_DTO_FIELD_DEFAULT(String, routeName, ZH_WORDS_GETTER("waybill.field.routeName"));
	// Transport distance
	API_DTO_FIELD_DEFAULT(Int64, distance, ZH_WORDS_GETTER("waybill.field.distance"));
	// Loading time
	API_DTO_FIELD_DEFAULT(String, loadTime, ZH_WORDS_GETTER("waybill.field.loadTime"));
	// Unloading time
	API_DTO_FIELD_DEFAULT(String, unloadTime, ZH_WORDS_GETTER("waybill.field.unloadTime"));
	// Completion time
	API_DTO_FIELD_DEFAULT(String, completeTime, ZH_WORDS_GETTER("waybill.field.completeTime"));
	// Creator name
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("waybill.field.createUserName"));
	// Creation time
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("waybill.field.createTime"));
	// Last update time
	API_DTO_FIELD_DEFAULT(String, updateTime, ZH_WORDS_GETTER("waybill.field.updateTime"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILLLISTDTO_H_
