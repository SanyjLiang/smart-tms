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
#ifndef _WAYBILL_LIST_MAPPER_H_
#define _WAYBILL_LIST_MAPPER_H_

#include "Mapper.h"
#include "domain/do/waybill/WaybillListDO.h"

/**
 * Map one joined waybill list row into WaybillListDO.
 */
class WaybillListMapper : public Mapper<PtrWaybillListDO>
{
public:
	PtrWaybillListDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<WaybillListDO>();
		data->setWaybillId(resultSet->getUInt64("waybill_id"));
		data->setWaybillNumber(std::string(resultSet->getString("waybill_number")));
		data->setWaybillStatus(resultSet->getInt("waybill_status"));
		data->setAuditStatus(resultSet->getInt("audit_status"));
		data->setOrderId(resultSet->isNull("order_id") ? 0 : resultSet->getUInt64("order_id"));
		data->setShipperId(resultSet->isNull("shipper_id") ? 0 : resultSet->getUInt64("shipper_id"));
		data->setShipperName(resultSet->isNull("shipper_name")
			? std::string()
			: std::string(resultSet->getString("shipper_name")));
		data->setEnterpriseId(resultSet->getUInt64("enterprise_id"));
		data->setOrderType(resultSet->getInt("order_type"));
		data->setDriverId(resultSet->isNull("driver_id") ? 0 : resultSet->getUInt64("driver_id"));
		data->setDriverName(resultSet->isNull("driver_name")
			? std::string()
			: std::string(resultSet->getString("driver_name")));
		data->setDriverTelephone(resultSet->isNull("driver_telephone")
			? std::string()
			: std::string(resultSet->getString("driver_telephone")));
		data->setVehicleId(resultSet->isNull("vehicle_id") ? 0 : resultSet->getUInt64("vehicle_id"));
		data->setVehicleNumber(resultSet->isNull("vehicle_number")
			? std::string()
			: std::string(resultSet->getString("vehicle_number")));
		data->setFleetId(resultSet->isNull("fleet_id") ? 0 : resultSet->getUInt64("fleet_id"));
		data->setFleetName(resultSet->isNull("fleet_name")
			? std::string()
			: std::string(resultSet->getString("fleet_name")));
		data->setReceiveAmount(resultSet->isNull("receive_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("receive_amount")));
		data->setPayableAmount(resultSet->isNull("payable_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("payable_amount")));
		data->setSalaryAmount(resultSet->isNull("salary_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("salary_amount")));
		data->setCarCostAmount(resultSet->isNull("car_cost_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("car_cost_amount")));
		data->setPaidAmount(resultSet->isNull("paid_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("paid_amount")));
		data->setProfitAmount(resultSet->isNull("profit_amount")
			? 0.0
			: static_cast<double>(resultSet->getDouble("profit_amount")));
		data->setPayStatus(resultSet->getInt("pay_status"));
		data->setSettleType(resultSet->getInt("settle_type"));
		data->setSettleMode(resultSet->getInt("settle_mode"));
		data->setRouteName(resultSet->isNull("route_name")
			? std::string()
			: std::string(resultSet->getString("route_name")));
		data->setDistance(resultSet->isNull("distance") ? 0 : resultSet->getInt64("distance"));
		data->setLoadTime(resultSet->isNull("load_time")
			? std::string()
			: std::string(resultSet->getString("load_time")));
		data->setUnloadTime(resultSet->isNull("unload_time")
			? std::string()
			: std::string(resultSet->getString("unload_time")));
		data->setCompleteTime(resultSet->isNull("complete_time")
			? std::string()
			: std::string(resultSet->getString("complete_time")));
		data->setCreateUserName(resultSet->isNull("create_user_name")
			? std::string()
			: std::string(resultSet->getString("create_user_name")));
		data->setCreateTime(resultSet->isNull("create_time")
			? std::string()
			: std::string(resultSet->getString("create_time")));
		data->setUpdateTime(resultSet->isNull("update_time")
			? std::string()
			: std::string(resultSet->getString("update_time")));
		return data;
	}
};

#endif // !_WAYBILL_LIST_MAPPER_H_
