#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/23 20:30:00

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
#ifndef _CARCOSTOILPAYDO_H__
#define _CARCOSTOILPAYDO_H__

#include "DoInclude.h"

#include <cstdint>
// t_car_cost_oil_pay 表实体
class CarCostOilPayDO : public BaseDO
{
	// 油费支出ID
	MYSQL_SYNTHESIZE(uint64_t, oilPayId, OilPayId);
	// 企业id
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 司机ID
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 油卡ID
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// 燃料类型
	MYSQL_SYNTHESIZE(uint64_t, fuelType, FuelType);
	// 分类ID
	MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
	// 费用类型
	MYSQL_SYNTHESIZE(int32_t, costType, CostType);
	// 分类名字
	MYSQL_SYNTHESIZE(std::string, categoryName, CategoryName);
	// 支付方式
	MYSQL_SYNTHESIZE(int32_t, payMode, PayMode);
	// 支出金额
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// 升数
	MYSQL_SYNTHESIZE(double, oilConsumption, OilConsumption);
	// 附件
	MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
	// 备注
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// 审核状态：1 待审 / 2 通过 / 3 驳回
	MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
	// 审核备注
	MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
	// 创建人ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人姓名
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// 创建人类型
	MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
	// 创建人类型描述
	MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
public:
	CarCostOilPayDO() : BaseDO("t_car_cost_oil_pay")
	{
		MYSQL_ADD_FIELD_PK("oil_pay_id", "ull", oilPayId);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
		MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ull", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ull", vehicleId, false);
		MYSQL_ADD_FIELD("oil_card_id", "ull", oilCardId);
		MYSQL_ADD_FIELD_NULLABLE("fuel_type", "ull", fuelType, false);
		MYSQL_ADD_FIELD_NULLABLE("category_id", "ull", categoryId, false);
		MYSQL_ADD_FIELD_NULLABLE("cost_type", "i", costType, false);
		MYSQL_ADD_FIELD_NULLABLE("category_name", "s", categoryName, false);
		MYSQL_ADD_FIELD_NULLABLE("pay_mode", "i", payMode, false);
		MYSQL_ADD_FIELD_NULLABLE("amount", "d", amount, false);
		MYSQL_ADD_FIELD("oil_consumption", "d", oilConsumption);
		MYSQL_ADD_FIELD("attachment", "s", attachment);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

typedef std::shared_ptr<CarCostOilPayDO> PtrCarCostOilPayDO;

#endif // !_CARCOSTOILPAYDO_H__
