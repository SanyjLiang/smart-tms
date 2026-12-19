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
#ifndef _CAR_COST_UREA_PAY_DO_
#define _CAR_COST_UREA_PAY_DO_

#include "../DoInclude.h"

/**
 * 自有车-尿素支出实体类 (Data Object)
 * 映射数据库表: t_car_cost_urea_pay
 */
class CarCostUreaPayDO : public BaseDO
{
	// 尿素支出主键ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, ureaPayId, UreaPayId);
	// 企业ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 关联运单ID (bigint, 可为NULL)
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 司机ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 油卡ID (bigint, 当 pay_mode=2 时有效, 可为NULL)
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// 费用分类ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	// 费用类型: 40-尿素 (tinyint)
	MYSQL_SYNTHESIZE(int, costType, CostType);
	// 分类名字 (varchar(100))
	MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
	// 支付方式: 1-现金, 2-油卡 (tinyint(1))
	MYSQL_SYNTHESIZE(int, payMode, PayMode);
	// 支出金额 (decimal(20,4))
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// 凭证附件路径/URL (varchar(1000))
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// 备注说明 (varchar(200))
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
	CarCostUreaPayDO() : BaseDO("t_car_cost_urea_pay")
	{
		MYSQL_ADD_FIELD_PK("urea_pay_id", "ull", ureaPayId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ull", oilCardId, true);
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

typedef std::shared_ptr<CarCostUreaPayDO> PtrCarCostUreaPayDO;

#endif // !_CAR_COST_UREA_PAY_DO_
