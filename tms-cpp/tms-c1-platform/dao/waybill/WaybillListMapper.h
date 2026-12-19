#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/30 10:00:00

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
#ifndef _WAYBILL_LIST_MAPPER_
#define _WAYBILL_LIST_MAPPER_

#include "Mapper.h"

#include <cstdint>
#include <string>

/**
 * @brief One row of the waybill list query.
 *        The columns come from t_waybill, joined with t_shipper, t_driver,
 *        t_vehicle and t_fleet.
 */
struct WaybillListRow
{
	// Waybill id
	int64_t waybillId{};
	// Waybill number
	std::string waybillNumber;
	// Waybill status
	int32_t waybillStatus{};
	// Audit status
	int32_t auditStatus{};
	// Order id
	int64_t orderId{};
	// Shipper id
	int64_t shipperId{};
	// Shipper name, from t_shipper
	std::string shipperName;
	// Enterprise id
	int64_t enterpriseId{};
	// Order type
	int32_t orderType{};
	// Driver id
	int64_t driverId{};
	// Driver name, from t_driver
	std::string driverName;
	// Driver telephone, from t_driver
	std::string driverTelephone;
	// Vehicle id
	int64_t vehicleId{};
	// Vehicle number, from t_vehicle
	std::string vehicleNumber;
	// Fleet id
	int64_t fleetId{};
	// Fleet name, from t_fleet
	std::string fleetName;
	// Total received amount
	double receiveAmount{};
	// Total payable amount
	double payableAmount{};
	// Salary amount of the driver
	double salaryAmount{};
	// Vehicle cost amount
	double carCostAmount{};
	// Already paid amount
	double paidAmount{};
	// Profit amount
	double profitAmount{};
	// Pay status
	int32_t payStatus{};
	// Settle type
	int32_t settleType{};
	// Settle mode
	int32_t settleMode{};
	// Route name
	std::string routeName;
	// Transport distance
	int64_t distance{};
	// Loading time
	std::string loadTime;
	// Unloading time
	std::string unloadTime;
	// Completion time
	std::string completeTime;
	// Creator name
	std::string createUserName;
	// Creation time
	std::string createTime;
	// Last update time
	std::string updateTime;
};

typedef std::shared_ptr<WaybillListRow> PtrWaybillListRow;

/**
 * @brief Mapper of the waybill list row.
 *        Nullable columns are guarded with isNull so that a NULL never
 *        reaches the DTO.
 */
class WaybillListMapper : public Mapper<PtrWaybillListRow>
{
public:
	PtrWaybillListRow mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillListRow>();
		data->waybillId = resultSet->getInt64("waybill_id");
		data->waybillNumber = resultSet->isNull("waybill_number")
			? std::string()
			: std::string(resultSet->getString("waybill_number"));
		data->waybillStatus = resultSet->getInt("waybill_status");
		data->auditStatus = resultSet->getInt("audit_status");
		data->orderId = resultSet->isNull("order_id")
			? static_cast<int64_t>(0)
			: resultSet->getInt64("order_id");
		data->shipperId = resultSet->isNull("shipper_id")
			? static_cast<int64_t>(0)
			: resultSet->getInt64("shipper_id");
		data->shipperName = resultSet->isNull("shipper_name")
			? std::string()
			: std::string(resultSet->getString("shipper_name"));
		data->enterpriseId = resultSet->getInt64("enterprise_id");
		data->orderType = resultSet->getInt("order_type");
		data->driverId = resultSet->isNull("driver_id")
			? static_cast<int64_t>(0)
			: resultSet->getInt64("driver_id");
		data->driverName = resultSet->isNull("driver_name")
			? std::string()
			: std::string(resultSet->getString("driver_name"));
		data->driverTelephone = resultSet->isNull("driver_telephone")
			? std::string()
			: std::string(resultSet->getString("driver_telephone"));
		data->vehicleId = resultSet->isNull("vehicle_id")
			? static_cast<int64_t>(0)
			: resultSet->getInt64("vehicle_id");
		data->vehicleNumber = resultSet->isNull("vehicle_number")
			? std::string()
			: std::string(resultSet->getString("vehicle_number"));
		data->fleetId = resultSet->isNull("fleet_id")
			? static_cast<int64_t>(0)
			: resultSet->getInt64("fleet_id");
		data->fleetName = resultSet->isNull("fleet_name")
			? std::string()
			: std::string(resultSet->getString("fleet_name"));
		data->receiveAmount = resultSet->isNull("receive_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("receive_amount"));
		data->payableAmount = resultSet->isNull("payable_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("payable_amount"));
		data->salaryAmount = resultSet->isNull("salary_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("salary_amount"));
		data->carCostAmount = resultSet->isNull("car_cost_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("car_cost_amount"));
		data->paidAmount = resultSet->isNull("paid_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("paid_amount"));
		data->profitAmount = resultSet->isNull("profit_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("profit_amount"));
		data->payStatus = resultSet->getInt("pay_status");
		data->settleType = resultSet->getInt("settle_type");
		data->settleMode = resultSet->getInt("settle_mode");
		data->routeName = resultSet->isNull("route_name")
			? std::string()
			: std::string(resultSet->getString("route_name"));
		data->distance = resultSet->isNull("distance")
			? static_cast<int64_t>(0)
			: resultSet->getInt64("distance");
		data->loadTime = resultSet->isNull("load_time")
			? std::string()
			: std::string(resultSet->getString("load_time"));
		data->unloadTime = resultSet->isNull("unload_time")
			? std::string()
			: std::string(resultSet->getString("unload_time"));
		data->completeTime = resultSet->isNull("complete_time")
			? std::string()
			: std::string(resultSet->getString("complete_time"));
		data->createUserName = resultSet->isNull("create_user_name")
			? std::string()
			: std::string(resultSet->getString("create_user_name"));
		data->createTime = resultSet->isNull("create_time")
			? std::string()
			: std::string(resultSet->getString("create_time"));
		data->updateTime = resultSet->isNull("update_time")
			? std::string()
			: std::string(resultSet->getString("update_time"));
		return data;
	}
};

#endif // !_WAYBILL_LIST_MAPPER_
