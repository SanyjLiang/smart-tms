#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/28 15:30:00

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
#ifndef _CAR_COST_TABULATION_DO_
#define _CAR_COST_TABULATION_DO_

#include "../DoInclude.h"

/**
 * 自有车费用汇总列表实体类 (Data Object)
 * 映射数据库表: t_car_cost_tabulation
 */
class CarCostTabulationDO : public BaseDO
{
	// 自有车费用列表ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, tabulationId, TabulationId);
	// 企业ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 关联运单ID (bigint, 可为NULL)
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 自有车模块记录ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, moduleId, ModuleId);
	// 模块类型: 1-出车款/现金申请, 2-油卡充值, 3-现金支出, 4-油费支出, 5-ETC支出, 6-尿素支出 (tinyint)
	MYSQL_SYNTHESIZE(int, moduleType, ModuleType);
	// 金额 (decimal(20,2))
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// 审核状态: 1-待审核, 2-待打款, 3-已打款, 4-已驳回 (tinyint)
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// 审核备注 (varchar(200))
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// 司机ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆ID (bigint)
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 费用分类ID (bigint, 可为NULL)
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	// 油卡ID (bigint, 可为NULL)
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// 创建人类型: 1-企业, 2-司机 (tinyint)
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// 创建人类型描述 (varchar(100))
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// 创建时间 (datetime)
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间 (datetime)
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	CarCostTabulationDO() : BaseDO("t_car_cost_tabulation")
	{
		MYSQL_ADD_FIELD_PK("tabulation_id", "ull", tabulationId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, true);
		MYSQL_ADD_FIELD("module_id", "ull", moduleId);
		MYSQL_ADD_FIELD("module_type", "i", moduleType);
		MYSQL_ADD_FIELD("amount", "d", amount);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD_NULLABLE("category_id", "ull", categoryId, true);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ull", oilCardId, true);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<CarCostTabulationDO> PtrCarCostTabulationDO;

#endif // !_CAR_COST_TABULATION_DO_
