#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/24 16:40:11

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
#ifndef _WAYBILL_DO_
#define _WAYBILL_DO_

#include "../DoInclude.h"
#include <memory>

/**
 * Data object of table t_waybill.
 * Only the columns used by the waybill status operations are mapped.
 */
class WaybillDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
	MYSQL_SYNTHESIZE(string, completeTime, CompleteTime);
	MYSQL_SYNTHESIZE(int, settleType, SettleType);
	MYSQL_SYNTHESIZE(int, cashPayStatus, CashPayStatus);
	MYSQL_SYNTHESIZE(double, payableCashAmount, PayableCashAmount);
	MYSQL_SYNTHESIZE(double, payableOilCardAmount, PayableOilCardAmount);
public:
	WaybillDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("waybill_number", "s", waybillNumber);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("waybill_status", "i", waybillStatus);
		MYSQL_ADD_FIELD_NULLABLE("complete_time", "s", completeTime, true);
		MYSQL_ADD_FIELD("settle_type", "i", settleType);
		MYSQL_ADD_FIELD("cash_pay_status", "i", cashPayStatus);
		MYSQL_ADD_FIELD("payable_cash_amount", "d", payableCashAmount);
		MYSQL_ADD_FIELD("payable_oil_card_amount", "d", payableOilCardAmount);
	}
};

typedef std::shared_ptr<WaybillDO> PtrWaybillDO;

#endif // !_WAYBILL_DO_
