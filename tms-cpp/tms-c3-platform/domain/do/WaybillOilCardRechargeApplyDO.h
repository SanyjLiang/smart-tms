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
#ifndef _WAYBILLOILCARDRECHARGEAPPLYDO_H__
#define _WAYBILLOILCARDRECHARGEAPPLYDO_H__

#include "DoInclude.h"

#include <cstdint>
// t_waybill_oil_card_recharge_apply 表实体
class WaybillOilCardRechargeApplyDO : public BaseDO
{
	// ID
	MYSQL_SYNTHESIZE(uint64_t, rechargeApplyId, RechargeApplyId);
	// 充值单号
	MYSQL_SYNTHESIZE(std::string, rechargeApplyNo, RechargeApplyNo);
	// 单据类型
	MYSQL_SYNTHESIZE(int32_t, orderType, OrderType);
	// 企业id
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 网货企业id
	MYSQL_SYNTHESIZE(uint64_t, nftEnterpriseId, NftEnterpriseId);
	// 油卡主卡的所属公司
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardEnterpriseId, MasterOilCardEnterpriseId);
	// 油卡ID
	MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
	// 油卡卡号
	MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
	// 运单ID
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// 司机id
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// 车辆id
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 充值金额
	MYSQL_SYNTHESIZE(double, amount, Amount);
	// 网络货运费
	MYSQL_SYNTHESIZE(double, nftAmount, NftAmount);
	// 是否核销
	MYSQL_SYNTHESIZE(int32_t, verificationFlag, VerificationFlag);
	// 核销附件
	MYSQL_SYNTHESIZE(std::string, verificationAttachment, VerificationAttachment);
	// 核销备注
	MYSQL_SYNTHESIZE(std::string, verificationRemark, VerificationRemark);
	// 核销人
	MYSQL_SYNTHESIZE(uint64_t, verificationUserId, VerificationUserId);
	// 核销人名称
	MYSQL_SYNTHESIZE(std::string, verificationUserName, VerificationUserName);
	// 核销时间
	MYSQL_SYNTHESIZE(std::string, verificationTime, VerificationTime);
	// 是否充值
	MYSQL_SYNTHESIZE(int32_t, rechargeFlag, RechargeFlag);
	// 充值附件
	MYSQL_SYNTHESIZE(std::string, rechargeAttachment, RechargeAttachment);
	// 充值人
	MYSQL_SYNTHESIZE(uint64_t, rechargeUserId, RechargeUserId);
	// 充值人名称
	MYSQL_SYNTHESIZE(std::string, rechargeUserName, RechargeUserName);
	// 充值时间
	MYSQL_SYNTHESIZE(std::string, rechargeTime, RechargeTime);
	// 备注
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// 审核状态：1 待审 / 2 通过 / 3 驳回
	MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
	// 流程实例id
	MYSQL_SYNTHESIZE(uint64_t, flowInstanceId, FlowInstanceId);
	// 是否增加油卡预分配金额
	MYSQL_SYNTHESIZE(int32_t, addPreDistributionBalanceFlag, AddPreDistributionBalanceFlag);
	// 是否减少油卡预分配金额
	MYSQL_SYNTHESIZE(int32_t, reducePreDistributionBalanceFlag, ReducePreDistributionBalanceFlag);
	// 禁用标记：0 启用 / 1 停用
	MYSQL_SYNTHESIZE(int32_t, disabledFlag, DisabledFlag);
	// 作废备注
	MYSQL_SYNTHESIZE(std::string, disabledRemark, DisabledRemark);
	// 创建人ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人姓名
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// 更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	// 油卡主卡ID
	MYSQL_SYNTHESIZE(uint64_t, masterOilCardId, MasterOilCardId);
	// 油卡主卡卡号
	MYSQL_SYNTHESIZE(std::string, masterOilCardNo, MasterOilCardNo);
	// 油卡主卡公司名称
	MYSQL_SYNTHESIZE(std::string, masterOilCardEnterpriseName, MasterOilCardEnterpriseName);
	// 是否选择了中邦油卡
	MYSQL_SYNTHESIZE(int32_t, oilCardNftFlag, OilCardNftFlag);
public:
	WaybillOilCardRechargeApplyDO() : BaseDO("t_waybill_oil_card_recharge_apply")
	{
		MYSQL_ADD_FIELD_PK("recharge_apply_id", "ull", rechargeApplyId);
		MYSQL_ADD_FIELD_NULLABLE("recharge_apply_no", "s", rechargeApplyNo, false);
		MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ull", nftEnterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("master_oil_card_enterprise_id", "ull", masterOilCardEnterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ull", oilCardId, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_no", "s", oilCardNo, false);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ull", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ull", vehicleId, false);
		MYSQL_ADD_FIELD_NULLABLE("amount", "d", amount, false);
		MYSQL_ADD_FIELD_NULLABLE("nft_amount", "d", nftAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("verification_flag", "i", verificationFlag, false);
		MYSQL_ADD_FIELD("verification_attachment", "s", verificationAttachment);
		MYSQL_ADD_FIELD("verification_remark", "s", verificationRemark);
		MYSQL_ADD_FIELD("verification_user_id", "ull", verificationUserId);
		MYSQL_ADD_FIELD("verification_user_name", "s", verificationUserName);
		MYSQL_ADD_FIELD("verification_time", "dt", verificationTime);
		MYSQL_ADD_FIELD_NULLABLE("recharge_flag", "i", rechargeFlag, false);
		MYSQL_ADD_FIELD("recharge_attachment", "s", rechargeAttachment);
		MYSQL_ADD_FIELD("recharge_user_id", "ull", rechargeUserId);
		MYSQL_ADD_FIELD("recharge_user_name", "s", rechargeUserName);
		MYSQL_ADD_FIELD("recharge_time", "dt", rechargeTime);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD("flow_instance_id", "ull", flowInstanceId);
		MYSQL_ADD_FIELD_NULLABLE("add_pre_distribution_balance_flag", "i", addPreDistributionBalanceFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("reduce_pre_distribution_balance_flag", "i", reducePreDistributionBalanceFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "i", disabledFlag, false);
		MYSQL_ADD_FIELD("disabled_remark", "s", disabledRemark);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD("master_oil_card_id", "ull", masterOilCardId);
		MYSQL_ADD_FIELD("master_oil_card_no", "s", masterOilCardNo);
		MYSQL_ADD_FIELD("master_oil_card_enterprise_name", "s", masterOilCardEnterpriseName);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_nft_flag", "i", oilCardNftFlag, false);
	}
};

typedef std::shared_ptr<WaybillOilCardRechargeApplyDO> PtrWaybillOilCardRechargeApplyDO;

#endif // !_WAYBILLOILCARDRECHARGEAPPLYDO_H__
