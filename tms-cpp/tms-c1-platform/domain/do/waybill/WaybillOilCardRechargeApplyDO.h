#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/11/25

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
#ifndef _WAYBILL_OIL_CARD_RECHARGE_APPLY_DO_H_
#define _WAYBILL_OIL_CARD_RECHARGE_APPLY_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * 油卡充值申请表 数据对象（t_waybill_oil_card_recharge_apply）
 */
class WaybillOilCardRechargeApplyDO : public BaseDO
{
	// 申请基础
	// 主键id
	MYSQL_SYNTHESIZE(int64_t, rechargeApplyId, RechargeApplyId);
	// 充值单号
	MYSQL_SYNTHESIZE(string, rechargeApplyNo, RechargeApplyNo);
	// 单据类型
	MYSQL_SYNTHESIZE(int32_t, orderType, OrderType);
	// 企业id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// 网货企业id
	MYSQL_SYNTHESIZE(int64_t, nftEnterpriseId, NftEnterpriseId);
	// 油卡主卡的所属公司
	MYSQL_SYNTHESIZE(int64_t, masterOilCardEnterpriseId, MasterOilCardEnterpriseId);
	// 油卡id
	MYSQL_SYNTHESIZE(int64_t, oilCardId, OilCardId);
	// 油卡卡号
	MYSQL_SYNTHESIZE(string, oilCardNo, OilCardNo);

	// 油卡与运单
	// 运单id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// 司机id
	MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
	// 车辆id
	MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);

	// 金额（decimal 用 string 精确承载，避免 double 精度丢失）
	// 充值金额
	MYSQL_SYNTHESIZE(string, amount, Amount);
	// 网络货运费
	MYSQL_SYNTHESIZE(string, nftAmount, NftAmount);

	// 核销信息
	// 是否核销
	MYSQL_SYNTHESIZE(int32_t, verificationFlag, VerificationFlag);
	// 核销附件（可空）
	MYSQL_SYNTHESIZE(string, verificationAttachment, VerificationAttachment);
	// 核销备注（可空）
	MYSQL_SYNTHESIZE(string, verificationRemark, VerificationRemark);
	// 核销人（可空）
	MYSQL_SYNTHESIZE(int64_t, verificationUserId, VerificationUserId);
	// 核销人名称（可空）
	MYSQL_SYNTHESIZE(string, verificationUserName, VerificationUserName);
	// 核销时间（可空）
	MYSQL_SYNTHESIZE(string, verificationTime, VerificationTime);

	// 充值信息与备注
	// 是否充值
	MYSQL_SYNTHESIZE(int32_t, rechargeFlag, RechargeFlag);
	// 充值附件（可空）
	MYSQL_SYNTHESIZE(string, rechargeAttachment, RechargeAttachment);
	// 充值人（可空）
	MYSQL_SYNTHESIZE(int64_t, rechargeUserId, RechargeUserId);
	// 充值人名称（可空）
	MYSQL_SYNTHESIZE(string, rechargeUserName, RechargeUserName);
	// 充值时间（可空）
	MYSQL_SYNTHESIZE(string, rechargeTime, RechargeTime);
	// 备注（可空）
	MYSQL_SYNTHESIZE(string, remark, Remark);

	// 审核与流程
	// 审核状态
	MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
	// 流程实例id（可空）
	MYSQL_SYNTHESIZE(int64_t, flowInstanceId, FlowInstanceId);

	// 标志
	// 是否增加油卡预分配金额
	MYSQL_SYNTHESIZE(int32_t, addPreDistributionBalanceFlag, AddPreDistributionBalanceFlag);
	// 是否减少油卡预分配金额
	MYSQL_SYNTHESIZE(int32_t, reducePreDistributionBalanceFlag, ReducePreDistributionBalanceFlag);
	// 是否作废
	MYSQL_SYNTHESIZE(int32_t, disabledFlag, DisabledFlag);
	// 作废备注（可空）
	MYSQL_SYNTHESIZE(string, disabledRemark, DisabledRemark);

	// 创建与更新
	// 创建人id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// 创建人
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

	// 主卡冗余与标志
	// 油卡主卡id（可空）
	MYSQL_SYNTHESIZE(int64_t, masterOilCardId, MasterOilCardId);
	// 油卡主卡卡号（可空）
	MYSQL_SYNTHESIZE(string, masterOilCardNo, MasterOilCardNo);
	// 油卡主卡公司名称（可空）
	MYSQL_SYNTHESIZE(string, masterOilCardEnterpriseName, MasterOilCardEnterpriseName);
	// 是否选择了中邦油卡
	MYSQL_SYNTHESIZE(int32_t, oilCardNftFlag, OilCardNftFlag);

public:
	WaybillOilCardRechargeApplyDO() : BaseDO("t_waybill_oil_card_recharge_apply")
	{
		MYSQL_ADD_FIELD_PK("recharge_apply_id", "ll", rechargeApplyId);
		MYSQL_ADD_FIELD_NULLABLE("recharge_apply_no", "s", rechargeApplyNo, false);
		MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ll", nftEnterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_enterprise_id", "ll", masterOilCardEnterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ll", oilCardId, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_no", "s", oilCardNo, false);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
		MYSQL_ADD_FIELD_NULLABLE("amount", "s", amount, false);
		MYSQL_ADD_FIELD_NULLABLE("nft_amount", "s", nftAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("verification_flag", "i", verificationFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("verification_attachment", "s", verificationAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("verification_remark", "s", verificationRemark, true);
		MYSQL_ADD_FIELD_NULLABLE("verification_user_id", "ll", verificationUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("verification_user_name", "s", verificationUserName, true);
		MYSQL_ADD_FIELD_NULLABLE("verification_time", "dt", verificationTime, true);
		MYSQL_ADD_FIELD_NULLABLE("recharge_flag", "i", rechargeFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("recharge_attachment", "s", rechargeAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("recharge_user_id", "ll", rechargeUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("recharge_user_name", "s", rechargeUserName, true);
		MYSQL_ADD_FIELD_NULLABLE("recharge_time", "dt", rechargeTime, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("flow_instance_id", "ll", flowInstanceId, true);
		MYSQL_ADD_FIELD_NULLABLE("add_pre_distribution_balance_flag", "i", addPreDistributionBalanceFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("reduce_pre_distribution_balance_flag", "i", reducePreDistributionBalanceFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "i", disabledFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("disabled_remark", "s", disabledRemark, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_id", "ll", masterOilCardId, true);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_no", "s", masterOilCardNo, true);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_enterprise_name", "s", masterOilCardEnterpriseName, true);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_nft_flag", "i", oilCardNftFlag, false);
	}
};

// 给WaybillOilCardRechargeApplyDO智能指针设定一个别名方便使用
typedef std::shared_ptr<WaybillOilCardRechargeApplyDO> PtrWaybillOilCardRechargeApplyDO;

#endif // !_WAYBILL_OIL_CARD_RECHARGE_APPLY_DO_H_
