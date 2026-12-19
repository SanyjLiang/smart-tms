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
#ifndef _PAY_ORDER_DO_H_
#define _PAY_ORDER_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * 付款单 数据对象（t_pay_order）
 */
class PayOrderDO : public BaseDO
{
	// 归属信息
	// 付款单id（主键）
	MYSQL_SYNTHESIZE(int64_t, payOrderId, PayOrderId);
	// 付款单号
	MYSQL_SYNTHESIZE(string, payOrderNumber, PayOrderNumber);
	// 订单id
	MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
	// 单据类型 1普通 2网络 3安联
	MYSQL_SYNTHESIZE(int32_t, orderType, OrderType);
	// 网货企业id（可空）
	MYSQL_SYNTHESIZE(int64_t, nftEnterpriseId, NftEnterpriseId);
	// 运单id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// 付款单类型 0现金 10油卡
	MYSQL_SYNTHESIZE(int32_t, payOrderType, PayOrderType);
	// 企业id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// 货主id
	MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
	// 司机id
	MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
	// 车辆id
	MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
	// 车队id（可空）
	MYSQL_SYNTHESIZE(int64_t, fleetId, FleetId);
	// 油卡id（可空）
	MYSQL_SYNTHESIZE(int64_t, oilCardId, OilCardId);

	// 金额（decimal 用 string 精确承载，避免 double 精度丢失）
	// 应付总金额
	MYSQL_SYNTHESIZE(string, payableTotalAmount, PayableTotalAmount);
	// 已支付总金额
	MYSQL_SYNTHESIZE(string, paidTotalAmount, PaidTotalAmount);

	// 支付与审核状态
	// 凭证附件（可空）
	MYSQL_SYNTHESIZE(string, attachment, Attachment);
	// 交易流水号（可空）
	MYSQL_SYNTHESIZE(string, sequenceCode, SequenceCode);
	// 付款时间（可空）
	MYSQL_SYNTHESIZE(string, payTime, PayTime);
	// 审核状态
	MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
	// 付款单状态 0未申请 10未支付 20已支付 25支付失败 50作废
	MYSQL_SYNTHESIZE(int32_t, payOrderStatus, PayOrderStatus);
	// 是否核销
	MYSQL_SYNTHESIZE(int32_t, verificationFlag, VerificationFlag);

	// 备注与流程
	// 备注（可空）
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 审批流id（可空）
	MYSQL_SYNTHESIZE(int64_t, flowInstanceId, FlowInstanceId);

	// 创建信息
	// 创建人
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// 创建人名称
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	PayOrderDO() : BaseDO("t_pay_order")
	{
		MYSQL_ADD_FIELD_PK("pay_order_id", "ll", payOrderId);
		MYSQL_ADD_FIELD_NULLABLE("pay_order_number", "s", payOrderNumber, false);
		MYSQL_ADD_FIELD_NULLABLE("order_id", "ll", orderId, false);
		MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ll", nftEnterpriseId, true);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("pay_order_type", "i", payOrderType, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("shipper_id", "ll", shipperId, false);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
		MYSQL_ADD_FIELD_NULLABLE("fleet_id", "ll", fleetId, true);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ll", oilCardId, true);
		MYSQL_ADD_FIELD_NULLABLE("payable_total_amount", "s", payableTotalAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("paid_total_amount", "s", paidTotalAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
		MYSQL_ADD_FIELD_NULLABLE("sequence_code", "s", sequenceCode, true);
		MYSQL_ADD_FIELD_NULLABLE("pay_time", "dt", payTime, true);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("pay_order_status", "i", payOrderStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("verification_flag", "i", verificationFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("flow_instance_id", "ll", flowInstanceId, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

// 给PayOrderDO智能指针设定一个别名方便使用
typedef std::shared_ptr<PayOrderDO> PtrPayOrderDO;

#endif // !_PAY_ORDER_DO_H_
