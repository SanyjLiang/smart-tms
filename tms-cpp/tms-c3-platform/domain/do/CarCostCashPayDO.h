#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/11/24 13:30:00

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
#ifndef _CAR_COST_CASH_PAY_DO_
#define _CAR_COST_CASH_PAY_DO_

#include "DoInclude.h"

/**
 * Cash expense data object for owned vehicles, maps table t_car_cost_cash_pay.
 */
class CarCostCashPayDO : public BaseDO
{
	// CashPay id
	MYSQL_SYNTHESIZE(uint64_t, cashPayId, CashPayId);
	// Enterprise id
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Waybill id, nullable
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Driver id
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// Vehicle id
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// Cost category id
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	// Cost type
	MYSQL_SYNTHESIZE(int, costType, CostType);
	// Cost category name
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	// Pay mode
	MYSQL_SYNTHESIZE(int, payMode, PayMode);
	// Expense amount
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// Attachment £¬ nullable
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// Remark, nullable
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Audit remark, nullable
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// Creator id
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Creator type
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// Creator type description
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	CarCostCashPayDO() : BaseDO("t_car_cost_cash_pay")
	{
		MYSQL_ADD_FIELD_PK("cash_pay_id", "ull", cashPayId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("category_id", "ull", categoryId);
		MYSQL_ADD_FIELD("cost_type", "i", costType);
		MYSQL_ADD_FIELD("category_name", "s", categoryName);
		MYSQL_ADD_FIELD("pay_mode", "i", payMode);
		MYSQL_ADD_FIELD("amount", "d", amount);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<CarCostCashPayDO> PtrCarCostCashPayDO;

#endif // !_CAR_COST_CASH_PAY_DO_