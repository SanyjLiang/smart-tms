#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#ifndef _WAYBILL_LIST_DO_H_
#define _WAYBILL_LIST_DO_H_

#include "../DoInclude.h"

/**
 * Read model of the waybill list.
 * The names of the shipper, driver, vehicle and fleet come from the joined
 * tables, they are not persisted here.
 */
class WaybillListDO : public BaseDO
{
	// Waybill ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Waybill number
	MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
	// Waybill status
	MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Order ID
	MYSQL_SYNTHESIZE(uint64_t, orderId, OrderId);
	// Shipper ID
	MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
	// Shipper name, from t_shipper
	MYSQL_SYNTHESIZE(string, shipperName, ShipperName);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Order type
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	// Driver ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// Driver name, from t_driver
	MYSQL_SYNTHESIZE(string, driverName, DriverName);
	// Driver telephone, from t_driver
	MYSQL_SYNTHESIZE(string, driverTelephone, DriverTelephone);
	// Vehicle ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// Vehicle number, from t_vehicle
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	// Fleet ID
	MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
	// Fleet name, from t_fleet
	MYSQL_SYNTHESIZE(string, fleetName, FleetName);
	// Receive amount
	MYSQL_SYNTHESIZE(double, receiveAmount, ReceiveAmount);
	// Payable amount
	MYSQL_SYNTHESIZE(double, payableAmount, PayableAmount);
	// Salary amount
	MYSQL_SYNTHESIZE(double, salaryAmount, SalaryAmount);
	// Car cost amount
	MYSQL_SYNTHESIZE(double, carCostAmount, CarCostAmount);
	// Paid amount
	MYSQL_SYNTHESIZE(double, paidAmount, PaidAmount);
	// Profit amount
	MYSQL_SYNTHESIZE(double, profitAmount, ProfitAmount);
	// Pay status
	MYSQL_SYNTHESIZE(int, payStatus, PayStatus);
	// Settle type
	MYSQL_SYNTHESIZE(int, settleType, SettleType);
	// Settle mode
	MYSQL_SYNTHESIZE(int, settleMode, SettleMode);
	// Route name
	MYSQL_SYNTHESIZE(string, routeName, RouteName);
	// Distance
	MYSQL_SYNTHESIZE(int64_t, distance, Distance);
	// Load time
	MYSQL_SYNTHESIZE(string, loadTime, LoadTime);
	// Unload time
	MYSQL_SYNTHESIZE(string, unloadTime, UnloadTime);
	// Complete time
	MYSQL_SYNTHESIZE(string, completeTime, CompleteTime);
	// Creator name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	WaybillListDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("waybill_number", "s", waybillNumber);
		MYSQL_ADD_FIELD("waybill_status", "i", waybillStatus);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("order_id", "ull", orderId);
		MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("fleet_id", "ull", fleetId);
		MYSQL_ADD_FIELD("pay_status", "i", payStatus);
		MYSQL_ADD_FIELD("settle_type", "i", settleType);
		MYSQL_ADD_FIELD("settle_mode", "i", settleMode);
		MYSQL_ADD_FIELD_NULLABLE("route_name", "s", routeName, true);
		MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, true);
		MYSQL_ADD_FIELD_NULLABLE("load_time", "s", loadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("unload_time", "s", unloadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("complete_time", "s", completeTime, true);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<WaybillListDO> PtrWaybillListDO;

#endif // !_WAYBILL_LIST_DO_H_
