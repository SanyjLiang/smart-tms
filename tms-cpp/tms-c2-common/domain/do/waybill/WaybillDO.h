#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: 111
 @Date: 2026/11/26 19:15:00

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
#ifndef _WAYBILL_DO_H_
#define _WAYBILL_DO_H_

#include <cstdint>
#include "../DoInclude.h"

/**
 * Persistence object mapped to table t_waybill
 */
class WaybillDO : public BaseDO
{
	// Waybill unique ID
	MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
	// Waybill number
	MYSQL_SYNTHESIZE(std::string, waybillNumber, WaybillNumber);
	// Split transport flag (0 no, 1 yes)
	MYSQL_SYNTHESIZE(std::int32_t, splitTransportFlag, SplitTransportFlag);
	// Order ID
	MYSQL_SYNTHESIZE(std::int64_t, orderId, OrderId);
	// Shipper ID
	MYSQL_SYNTHESIZE(std::int64_t, shipperId, ShipperId);
	// Enterprise ID
	MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
	// Waybill order type (1 normal, 2 network freight, 3 alliance)
	MYSQL_SYNTHESIZE(std::int32_t, orderType, OrderType);
	// Tax point
	MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
	// Network freight enterprise ID
	MYSQL_SYNTHESIZE(std::int64_t, nftEnterpriseId, NftEnterpriseId);
	// Lead seal number
	MYSQL_SYNTHESIZE(std::string, leadSealNumber, LeadSealNumber);
	// Container number
	MYSQL_SYNTHESIZE(std::string, containerNumber, ContainerNumber);
	// Waybill status (10 pending, 20 in transit, 30 completed, 50 cancelled)
	MYSQL_SYNTHESIZE(std::int32_t, waybillStatus, WaybillStatus);
	// Audit status
	MYSQL_SYNTHESIZE(std::int32_t, auditStatus, AuditStatus);
	// Settle type (10 driver, 20 fleet)
	MYSQL_SYNTHESIZE(std::int32_t, settleType, SettleType);
	// Settle mode (10 pay on delivery, 20 monthly)
	MYSQL_SYNTHESIZE(std::int32_t, settleMode, SettleMode);
	// Driver ID
	MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
	// Vehicle ID
	MYSQL_SYNTHESIZE(std::int64_t, vehicleId, VehicleId);
	// Fleet ID
	MYSQL_SYNTHESIZE(std::int64_t, fleetId, FleetId);
	// Submit receivable accounting flag
	MYSQL_SYNTHESIZE(std::int32_t, submitReceiveFlag, SubmitReceiveFlag);
	// Total receivable amount
	MYSQL_SYNTHESIZE(double, receiveAmount, ReceiveAmount);
	// Total payable amount
	MYSQL_SYNTHESIZE(double, payableAmount, PayableAmount);
	// Salary amount
	MYSQL_SYNTHESIZE(double, salaryAmount, SalaryAmount);
	// Vehicle cost amount
	MYSQL_SYNTHESIZE(double, carCostAmount, CarCostAmount);
	// Paid amount
	MYSQL_SYNTHESIZE(double, paidAmount, PaidAmount);
	// Profit amount
	MYSQL_SYNTHESIZE(double, profitAmount, ProfitAmount);
	// Payable cash amount
	MYSQL_SYNTHESIZE(double, payableCashAmount, PayableCashAmount);
	// Cash payment status
	MYSQL_SYNTHESIZE(std::int32_t, cashPayStatus, CashPayStatus);
	// Payable oil card amount
	MYSQL_SYNTHESIZE(double, payableOilCardAmount, PayableOilCardAmount);
	// Oil card payment status
	MYSQL_SYNTHESIZE(std::int32_t, oilCardPayStatus, OilCardPayStatus);
	// Payment status
	MYSQL_SYNTHESIZE(std::int32_t, payStatus, PayStatus);
	// Remark
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// Goods delivery time
	MYSQL_SYNTHESIZE(std::string, deliverGoodsTime, DeliverGoodsTime);
	// Goods receive time
	MYSQL_SYNTHESIZE(std::string, receiveGoodsTime, ReceiveGoodsTime);
	// Loading pound list weight
	MYSQL_SYNTHESIZE(double, loadPoundListQuantity, LoadPoundListQuantity);
	// Unloading pound list weight
	MYSQL_SYNTHESIZE(double, unloadPoundListQuantity, UnloadPoundListQuantity);
	// Sign pound list weight
	MYSQL_SYNTHESIZE(double, signPoundListQuantity, SignPoundListQuantity);
	// Load time
	MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
	// Unload time
	MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
	// Complete time
	MYSQL_SYNTHESIZE(std::string, completeTime, CompleteTime);
	// Route name
	MYSQL_SYNTHESIZE(std::string, routeName, RouteName);
	// Transport distance
	MYSQL_SYNTHESIZE(std::int64_t, distance, Distance);
	// Receipt attachment
	MYSQL_SYNTHESIZE(std::string, receiptAttachment, ReceiptAttachment);
	// Truck dispatch order attachment
	MYSQL_SYNTHESIZE(std::string, truckOrderAttachment, TruckOrderAttachment);
	// Business date (billing month)
	MYSQL_SYNTHESIZE(std::string, businessDate, BusinessDate);
	// Transport mode (10 long-distance, 20 internal short-haul, 30 external short-haul)
	MYSQL_SYNTHESIZE(std::int32_t, transportMode, TransportMode);
	// Workflow instance ID
	MYSQL_SYNTHESIZE(std::int64_t, flowInstanceId, FlowInstanceId);
	// Creator user ID
	MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
	// Creator user name
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// Create time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
	WaybillDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_number", "s", waybillNumber, false);
		MYSQL_ADD_FIELD_NULLABLE("split_transport_flag", "i", splitTransportFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("order_id", "ll", orderId, false);
		MYSQL_ADD_FIELD_NULLABLE("shipper_id", "ll", shipperId, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
		MYSQL_ADD_FIELD_NULLABLE("tax_point", "d", taxPoint, false);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ll", nftEnterpriseId, true);
		MYSQL_ADD_FIELD_NULLABLE("lead_seal_number", "s", leadSealNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("container_number", "s", containerNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("waybill_status", "i", waybillStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("settle_type", "i", settleType, false);
		MYSQL_ADD_FIELD_NULLABLE("settle_mode", "i", settleMode, true);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
		MYSQL_ADD_FIELD_NULLABLE("fleet_id", "ll", fleetId, true);
		MYSQL_ADD_FIELD_NULLABLE("submit_receive_flag", "i", submitReceiveFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("receive_amount", "d", receiveAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("payable_amount", "d", payableAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("salary_amount", "d", salaryAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("car_cost_amount", "d", carCostAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("paid_amount", "d", paidAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("profit_amount", "d", profitAmount, true);
		MYSQL_ADD_FIELD_NULLABLE("payable_cash_amount", "d", payableCashAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("cash_pay_status", "i", cashPayStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("payable_oil_card_amount", "d", payableOilCardAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_pay_status", "i", oilCardPayStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("pay_status", "i", payStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("deliver_goods_time", "dt", deliverGoodsTime, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_goods_time", "dt", receiveGoodsTime, true);
		MYSQL_ADD_FIELD_NULLABLE("load_pound_list_quantity", "d", loadPoundListQuantity, true);
		MYSQL_ADD_FIELD_NULLABLE("unload_pound_list_quantity", "d", unloadPoundListQuantity, true);
		MYSQL_ADD_FIELD_NULLABLE("sign_pound_list_quantity", "d", signPoundListQuantity, true);
		MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, false);
		MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("complete_time", "dt", completeTime, true);
		MYSQL_ADD_FIELD_NULLABLE("route_name", "s", routeName, true);
		MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, false);
		MYSQL_ADD_FIELD_NULLABLE("receipt_attachment", "s", receiptAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("truck_order_attachment", "s", truckOrderAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("business_date", "dt", businessDate, true);
		MYSQL_ADD_FIELD_NULLABLE("transport_mode", "i", transportMode, false);
		MYSQL_ADD_FIELD_NULLABLE("flow_instance_id", "ll", flowInstanceId, true);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

using PtrWaybillDO = std::shared_ptr<WaybillDO>;

#endif // !_WAYBILL_DO_H_
