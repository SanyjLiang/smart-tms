#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/19 22:35:00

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
#ifndef _CAR_COST_CASH_RECEIVE_DO_
#define _CAR_COST_CASH_RECEIVE_DO_

#include "../DoInclude.h"

/**
 * 自有车-现金收入/出车款实体类 (Data Object)
 * 映射数据库表: t_car_cost_cash_receive
 */
class CarCostCashReceiveDO : public BaseDO
{
	// 现金收入/出车款主键ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, cashReceiveId, CashReceiveId);
	// 企业ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 关联运单ID (bigint, 可为NULL)
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 司机ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 收入/借款金额 (decimal(20,4))
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// 凭证附件路径/URL (varchar(1000))
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// 申请备注事由 (varchar(200))
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 审核状态: 10-待审核, 20-待打款, 30-已打款, 40-已驳回 (tinyint)
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// 审核备注/驳回原因 (varchar(200))
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// 创建人用户ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人姓名 (varchar(100))
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 创建人类型 (tinyint)
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// 创建人类型描述 (varchar(100))
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// 创建时间 (datetime)
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间 (datetime)
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	CarCostCashReceiveDO() : BaseDO("t_car_cost_cash_receive")
	{
		MYSQL_ADD_FIELD_PK("cash_receive_id", "ull", cashReceiveId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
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

typedef std::shared_ptr<CarCostCashReceiveDO> PtrCarCostCashReceiveDO;

#endif // !_CAR_COST_CASH_RECEIVE_DO_
