#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
 @Date: 2026/11/25 16:38:39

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
#ifndef _OIL_CARD_DO_H_
#define _OIL_CARD_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * OilCard data object, mapped to table t_oil_card.
 */
class OilCardDO : public BaseDO
{
	// Primary key, Oil card id
	MYSQL_SYNTHESIZE(int64_t, oilCardId, OilCardId);
	// Master oil card id
	MYSQL_SYNTHESIZE(int64_t, masterOilCardId, MasterOilCardId);
	// Oil card no
	MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Type
	MYSQL_SYNTHESIZE(int, type, Type);
	// Fuel type
	MYSQL_SYNTHESIZE(int, fuelType, FuelType);
	// Brand
	MYSQL_SYNTHESIZE(string, brand, Brand);
	// Purpose
	MYSQL_SYNTHESIZE(string, purpose, Purpose);
	// Receive user id
	MYSQL_SYNTHESIZE(int64_t, receiveUserId, ReceiveUserId);
	// Use driver id
	MYSQL_SYNTHESIZE(int64_t, useDriverId, UseDriverId);
	// Use vehicle id
	MYSQL_SYNTHESIZE(int64_t, useVehicleId, UseVehicleId);
	// Use time
	MYSQL_SYNTHESIZE(string, useTime, UseTime);
	// Begin balance
	MYSQL_SYNTHESIZE(double, beginBalance, BeginBalance);
	// Balance
	MYSQL_SYNTHESIZE(double, balance, Balance);
	// Pre distribution balance
	MYSQL_SYNTHESIZE(double, preDistributionBalance, PreDistributionBalance);
	// Pre recharge amount
	MYSQL_SYNTHESIZE(double, preRechargeAmount, PreRechargeAmount);
	// Password
	MYSQL_SYNTHESIZE(string, password, Password);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Fixed point flag
	MYSQL_SYNTHESIZE(bool, fixedPointFlag, FixedPointFlag);
	// Disabled flag
	MYSQL_SYNTHESIZE(bool, disabledFlag, DisabledFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	OilCardDO() : BaseDO("t_oil_card")
	{
		MYSQL_ADD_FIELD_PK("oil_card_id", "ll", oilCardId);
		MYSQL_ADD_FIELD("master_oil_card_id", "ll", masterOilCardId);
		MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, true);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD("fuel_type", "i", fuelType);
		MYSQL_ADD_FIELD_NULLABLE("brand", "s", brand, true);
		MYSQL_ADD_FIELD_NULLABLE("purpose", "s", purpose, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_user_id", "ll", receiveUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("use_driver_id", "ll", useDriverId, true);
		MYSQL_ADD_FIELD_NULLABLE("use_vehicle_id", "ll", useVehicleId, true);
		MYSQL_ADD_FIELD_NULLABLE("use_time", "dt", useTime, true);
		MYSQL_ADD_FIELD("begin_balance", "d", beginBalance);
		MYSQL_ADD_FIELD("balance", "d", balance);
		MYSQL_ADD_FIELD("pre_distribution_balance", "d", preDistributionBalance);
		MYSQL_ADD_FIELD("pre_recharge_amount", "d", preRechargeAmount);
		MYSQL_ADD_FIELD_NULLABLE("password", "s", password, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("fixed_point_flag", "b", fixedPointFlag);
		MYSQL_ADD_FIELD("disabled_flag", "b", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "b", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif // !_OIL_CARD_DO_H_
