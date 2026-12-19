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
#ifndef _OILCARDDO_H__
#define _OILCARDDO_H__

#include "DoInclude.h"

#include <cstdint>
// t_oil_card 表实体
class OilCardDO : public BaseDO
{
	// ID
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// 主卡ID
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardId, MasterOilCardId);
	// 油卡号
	MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
	// 所属公司
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 类型
	MYSQL_SYNTHESIZE(int32_t, type, Type);
	// 燃料类型
	MYSQL_SYNTHESIZE(int32_t, fuelType, FuelType);
	// 品牌
	MYSQL_SYNTHESIZE(std::string, brand, Brand);
	// 用途
	MYSQL_SYNTHESIZE(std::string, purpose, Purpose);
	// 领卡人
	MYSQL_SYNTHESIZE(uint64_t, receiveUserId, ReceiveUserId);
	// 持卡人
	MYSQL_SYNTHESIZE(uint64_t, useDriverId, UseDriverId);
	// 持卡车
	MYSQL_SYNTHESIZE(uint64_t, useVehicleId, UseVehicleId);
	// 持卡时间
	MYSQL_SYNTHESIZE(std::string, useTime, UseTime);
	// 期初余额
	MYSQL_SYNTHESIZE(double, beginBalance, BeginBalance);
	// 余额
	MYSQL_SYNTHESIZE(double, balance, Balance);
	// 待分配金额
	MYSQL_SYNTHESIZE(double, preDistributionBalance, PreDistributionBalance);
	// 计划充值金额
	MYSQL_SYNTHESIZE(double, preRechargeAmount, PreRechargeAmount);
	// 密码
	MYSQL_SYNTHESIZE(std::string, password, Password);
	// 备注
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// 是否定点加油
	MYSQL_SYNTHESIZE(int32_t, fixedPointFlag, FixedPointFlag);
	// 禁用标记：0 启用 / 1 停用
	MYSQL_SYNTHESIZE(int32_t, disabledFlag, DisabledFlag);
	// 删除标记：0 正常 / 1 已删除
	MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
	// 创建人ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人姓名
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// 更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
public:
	OilCardDO() : BaseDO("t_oil_card")
	{
		MYSQL_ADD_FIELD_PK("oil_card_id", "ull", oilCardId);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_id", "ull", masterOilCardId, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_no", "s", oilCardNo, false);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, false);
		MYSQL_ADD_FIELD_NULLABLE("fuel_type", "i", fuelType, false);
		MYSQL_ADD_FIELD("brand", "s", brand);
		MYSQL_ADD_FIELD("purpose", "s", purpose);
		MYSQL_ADD_FIELD("receive_user_id", "ull", receiveUserId);
		MYSQL_ADD_FIELD("use_driver_id", "ull", useDriverId);
		MYSQL_ADD_FIELD("use_vehicle_id", "ull", useVehicleId);
		MYSQL_ADD_FIELD("use_time", "dt", useTime);
		MYSQL_ADD_FIELD_NULLABLE("begin_balance", "d", beginBalance, false);
		MYSQL_ADD_FIELD_NULLABLE("balance", "d", balance, false);
		MYSQL_ADD_FIELD_NULLABLE("pre_distribution_balance", "d", preDistributionBalance, false);
		MYSQL_ADD_FIELD_NULLABLE("pre_recharge_amount", "d", preRechargeAmount, false);
		MYSQL_ADD_FIELD("password", "s", password);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("fixed_point_flag", "i", fixedPointFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "i", disabledFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif // !_OILCARDDO_H__
