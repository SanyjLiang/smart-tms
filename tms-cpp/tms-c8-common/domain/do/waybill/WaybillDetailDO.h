#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:30:00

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
#ifndef _WAYBILL_DETAIL_DO_H_
#define _WAYBILL_DETAIL_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Read only view object of the mobile waybill detail.
 * The driver name and the vehicle number come from the joined
 * tables t_driver and t_vehicle, so they are not persisted here.
 */
class WaybillDetailDO : public BaseDO
{
	// Waybill ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Waybill number
	MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
	// Waybill status, 10 waiting, 20 transporting, 30 completed, 50 cancelled
	MYSQL_SYNTHESIZE(int32_t, waybillStatus, WaybillStatus);
	// Route name
	MYSQL_SYNTHESIZE(string, routeName, RouteName);
	// Lead seal number
	MYSQL_SYNTHESIZE(string, leadSealNumber, LeadSealNumber);
	// Driver name, from t_driver
	MYSQL_SYNTHESIZE(string, driverName, DriverName);
	// Vehicle number, from t_vehicle
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);

public:
	WaybillDetailDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("waybill_number", "s", waybillNumber);
		MYSQL_ADD_FIELD("waybill_status", "i", waybillStatus);
		MYSQL_ADD_FIELD_NULLABLE("route_name", "s", routeName, true);
		MYSQL_ADD_FIELD_NULLABLE("lead_seal_number", "s", leadSealNumber, true);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<WaybillDetailDO> PtrWaybillDetailDO;

#endif // !_WAYBILL_DETAIL_DO_H_
