#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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

#include "../DoInclude.h"

/**
 * Oil card data object, maps to table t_oil_card.
 */
class OilCardDO : public BaseDO
{
	// Oil card ID
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// Master oil card ID
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardId, MasterOilCardId);
	// Oil card number
	MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);
	// Enterprise ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Card type
	MYSQL_SYNTHESIZE(string, type, Type);
	// Fuel type
	MYSQL_SYNTHESIZE(string, fuelType, FuelType);
	// Card brand
	MYSQL_SYNTHESIZE(string, brand, Brand);
	// Card purpose
	MYSQL_SYNTHESIZE(string, purpose, Purpose);
	// Receive user ID
	MYSQL_SYNTHESIZE(uint64_t, receiveUserId, ReceiveUserId);
	// Driver ID who uses the card
	MYSQL_SYNTHESIZE(uint64_t, useDriverId, UseDriverId);
	// Vehicle ID which uses the card
	MYSQL_SYNTHESIZE(uint64_t, useVehicleId, UseVehicleId);
	// Card use time
	MYSQL_SYNTHESIZE(string, useTime, UseTime);
	// Begin balance
	MYSQL_SYNTHESIZE(string, beginBalance, BeginBalance);
	// Current balance
	MYSQL_SYNTHESIZE(string, balance, Balance);
	// Pre-distribution balance
	MYSQL_SYNTHESIZE(string, preDistributionBalance, PreDistributionBalance);
	// Pre-recharge amount
	MYSQL_SYNTHESIZE(string, preRechargeAmount, PreRechargeAmount);
	// Card password
	MYSQL_SYNTHESIZE(string, password, Password);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Fixed point flag
	MYSQL_SYNTHESIZE(int, fixedPointFlag, FixedPointFlag);
	// Disabled flag
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// Deleted flag
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Creator user ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	OilCardDO() : BaseDO("t_oil_card")
	{
		MYSQL_ADD_FIELD_PK("oil_card_id", "ull", oilCardId);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_id", "ull", masterOilCardId, true);
		MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("type", "s", type, true);
		MYSQL_ADD_FIELD_NULLABLE("fuel_type", "s", fuelType, true);
		MYSQL_ADD_FIELD_NULLABLE("brand", "s", brand, true);
		MYSQL_ADD_FIELD_NULLABLE("purpose", "s", purpose, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_user_id", "ull", receiveUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("use_driver_id", "ull", useDriverId, true);
		MYSQL_ADD_FIELD_NULLABLE("use_vehicle_id", "ull", useVehicleId, true);
		MYSQL_ADD_FIELD_NULLABLE("use_time", "s", useTime, true);
		MYSQL_ADD_FIELD_NULLABLE("begin_balance", "s", beginBalance, true);
		MYSQL_ADD_FIELD_NULLABLE("balance", "s", balance, true);
		MYSQL_ADD_FIELD_NULLABLE("pre_distribution_balance", "s", preDistributionBalance, true);
		MYSQL_ADD_FIELD_NULLABLE("pre_recharge_amount", "s", preRechargeAmount, true);
		MYSQL_ADD_FIELD_NULLABLE("password", "s", password, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("fixed_point_flag", "i", fixedPointFlag);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias for convenient use
typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif // !_OIL_CARD_DO_H_
