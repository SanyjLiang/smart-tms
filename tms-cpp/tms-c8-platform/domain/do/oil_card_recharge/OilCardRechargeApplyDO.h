#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:31:12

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
#ifndef _OIL_CARD_RECHARGE_APPLY_DO_
#define _OIL_CARD_RECHARGE_APPLY_DO_

#include "../DoInclude.h"
#include <memory>

/**
 * Data object of table t_waybill_oil_card_recharge_apply.
 */
class OilCardRechargeApplyDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, rechargeApplyId, RechargeApplyId);
	MYSQL_SYNTHESIZE(string, rechargeApplyNo, RechargeApplyNo);
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, nftEnterpriseId, NftEnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardEnterpriseId, MasterOilCardEnterpriseId);
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardId, MasterOilCardId);
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	MYSQL_SYNTHESIZE(double, amount, Amount);
	MYSQL_SYNTHESIZE(double, nftAmount, NftAmount);
	MYSQL_SYNTHESIZE(int, verificationFlag, VerificationFlag);
	MYSQL_SYNTHESIZE(int, rechargeFlag, RechargeFlag);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(int, addPreDistributionBalanceFlag, AddPreDistributionBalanceFlag);
	MYSQL_SYNTHESIZE(int, reducePreDistributionBalanceFlag, ReducePreDistributionBalanceFlag);
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	MYSQL_SYNTHESIZE(int, oilCardNftFlag, OilCardNftFlag);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
public:
	OilCardRechargeApplyDO() : BaseDO("t_waybill_oil_card_recharge_apply")
	{
		MYSQL_ADD_FIELD_PK("recharge_apply_id", "ull", rechargeApplyId);
		MYSQL_ADD_FIELD("recharge_apply_no", "s", rechargeApplyNo);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("nft_enterprise_id", "ull", nftEnterpriseId);
		MYSQL_ADD_FIELD("master_oil_card_enterprise_id", "ull", masterOilCardEnterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_id", "ull", masterOilCardId, true);
		MYSQL_ADD_FIELD("oil_card_id", "ull", oilCardId);
		MYSQL_ADD_FIELD("oil_card_no", "s", oilCardNo);
		MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("amount", "d", amount);
		MYSQL_ADD_FIELD("nft_amount", "d", nftAmount);
		MYSQL_ADD_FIELD("verification_flag", "i", verificationFlag);
		MYSQL_ADD_FIELD("recharge_flag", "i", rechargeFlag);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("add_pre_distribution_balance_flag", "i", addPreDistributionBalanceFlag);
		MYSQL_ADD_FIELD("reduce_pre_distribution_balance_flag", "i", reducePreDistributionBalanceFlag);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("oil_card_nft_flag", "i", oilCardNftFlag);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
	}
};

typedef std::shared_ptr<OilCardRechargeApplyDO> PtrOilCardRechargeApplyDO;

#endif // !_OIL_CARD_RECHARGE_APPLY_DO_
