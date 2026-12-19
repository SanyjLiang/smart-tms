#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:16:22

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
#ifndef _PAY_ORDER_DO_
#define _PAY_ORDER_DO_

#include "../DoInclude.h"
#include <memory>

/**
 * Data object of table t_pay_order.
 */
class PayOrderDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, payOrderId, PayOrderId);
	MYSQL_SYNTHESIZE(string, payOrderNumber, PayOrderNumber);
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	MYSQL_SYNTHESIZE(int, payOrderType, PayOrderType);
	MYSQL_SYNTHESIZE(double, payableTotalAmount, PayableTotalAmount);
	MYSQL_SYNTHESIZE(int, payOrderStatus, PayOrderStatus);
	MYSQL_SYNTHESIZE(int, verificationFlag, VerificationFlag);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
public:
	PayOrderDO() : BaseDO("t_pay_order")
	{
		MYSQL_ADD_FIELD_PK("pay_order_id", "ull", payOrderId);
		MYSQL_ADD_FIELD("pay_order_number", "s", payOrderNumber);
		MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("pay_order_type", "i", payOrderType);
		MYSQL_ADD_FIELD("payable_total_amount", "d", payableTotalAmount);
		MYSQL_ADD_FIELD("pay_order_status", "i", payOrderStatus);
		MYSQL_ADD_FIELD("verification_flag", "i", verificationFlag);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
	}
};

typedef std::shared_ptr<PayOrderDO> PtrPayOrderDO;

#endif // !_PAY_ORDER_DO_
