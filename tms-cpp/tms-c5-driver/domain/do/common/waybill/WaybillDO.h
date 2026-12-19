#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: PiPi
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
#ifndef _WAYBILL_DO_H_
#define _WAYBILL_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Waybill data object, mapped to table t_waybill.
 */
class WaybillDO : public BaseDO
{
	// Primary key, Waybill id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// Waybill number
	MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
	// Split transport flag
	MYSQL_SYNTHESIZE(int, splitTransportFlag, SplitTransportFlag);
	// Order id
	MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
	// Shipper id
	MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Order type
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	// Tax point
	MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
	// Nft enterprise id
	MYSQL_SYNTHESIZE(int64_t, nftEnterpriseId, NftEnterpriseId);
	// Lead seal number
	MYSQL_SYNTHESIZE(string, leadSealNumber, LeadSealNumber);
	// Container number
	MYSQL_SYNTHESIZE(string, containerNumber, ContainerNumber);
	// Waybill status
	MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Settle type
	MYSQL_SYNTHESIZE(int, settleType, SettleType);
	// Settle mode
	MYSQL_SYNTHESIZE(int, settleMode, SettleMode);
	// Driver id
	MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
	// Vehicle id
	MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
	// Fleet id
	MYSQL_SYNTHESIZE(int64_t, fleetId, FleetId);
	// Submit receive flag
	MYSQL_SYNTHESIZE(int, submitReceiveFlag, SubmitReceiveFlag);
	// Receive amount
	MYSQL_SYNTHESIZE(double, receiveAmount, ReceiveAmount);
	// Payable amount
	MYSQL_SYNTHESIZE(double, payableAmount, PayableAmount);
	// Salary amount
	MYSQL_SYNTHESIZE(double, salaryAmount, SalaryAmount);
	// Car cost amount
	MYSQL_SYNTHESIZE(double, carCostAmount, CarCostAmount);
	// Paid amount
	MYSQL_SYNTHESIZE(double, paidAmount, PaidAmount);
	// Profit amount
	MYSQL_SYNTHESIZE(double, profitAmount, ProfitAmount);
	// Payable cash amount
	MYSQL_SYNTHESIZE(double, payableCashAmount, PayableCashAmount);
	// Cash pay status
	MYSQL_SYNTHESIZE(int, cashPayStatus, CashPayStatus);
	// Payable oil card amount
	MYSQL_SYNTHESIZE(double, payableOilCardAmount, PayableOilCardAmount);
	// Oil card pay status
	MYSQL_SYNTHESIZE(int, oilCardPayStatus, OilCardPayStatus);
	// Pay status
	MYSQL_SYNTHESIZE(int, payStatus, PayStatus);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Deliver goods time
	MYSQL_SYNTHESIZE(string, deliverGoodsTime, DeliverGoodsTime);
	// Receive goods time
	MYSQL_SYNTHESIZE(string, receiveGoodsTime, ReceiveGoodsTime);
	// Load pound list quantity
	MYSQL_SYNTHESIZE(double, loadPoundListQuantity, LoadPoundListQuantity);
	// Unload pound list quantity
	MYSQL_SYNTHESIZE(double, unloadPoundListQuantity, UnloadPoundListQuantity);
	// Sign pound list quantity
	MYSQL_SYNTHESIZE(double, signPoundListQuantity, SignPoundListQuantity);
	// Load time
	MYSQL_SYNTHESIZE(string, loadTime, LoadTime);
	// Unload time
	MYSQL_SYNTHESIZE(string, unloadTime, UnloadTime);
	// Complete time
	MYSQL_SYNTHESIZE(string, completeTime, CompleteTime);
	// Route name
	MYSQL_SYNTHESIZE(string, routeName, RouteName);
	// Distance
	MYSQL_SYNTHESIZE(int64_t, distance, Distance);
	// Receipt attachment
	MYSQL_SYNTHESIZE(string, receiptAttachment, ReceiptAttachment);
	// Truck order attachment
	MYSQL_SYNTHESIZE(string, truckOrderAttachment, TruckOrderAttachment);
	// Business date
	MYSQL_SYNTHESIZE(string, businessDate, BusinessDate);
	// Transport mode
	MYSQL_SYNTHESIZE(int, transportMode, TransportMode);
	// Flow instance id
	MYSQL_SYNTHESIZE(int64_t, flowInstanceId, FlowInstanceId);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	WaybillDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD("waybill_number", "s", waybillNumber);
		MYSQL_ADD_FIELD("split_transport_flag", "i", splitTransportFlag);
		MYSQL_ADD_FIELD("order_id", "ll", orderId);
		MYSQL_ADD_FIELD("shipper_id", "ll", shipperId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("order_type", "i", orderType);
		MYSQL_ADD_FIELD("tax_point", "d", taxPoint);
		MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ll", nftEnterpriseId, true);
		MYSQL_ADD_FIELD_NULLABLE("lead_seal_number", "s", leadSealNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("container_number", "s", containerNumber, true);
		MYSQL_ADD_FIELD("waybill_status", "i", waybillStatus);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("settle_type", "i", settleType);
		MYSQL_ADD_FIELD_NULLABLE("settle_mode", "i", settleMode, true);
		MYSQL_ADD_FIELD("driver_id", "ll", driverId);
		MYSQL_ADD_FIELD("vehicle_id", "ll", vehicleId);
		MYSQL_ADD_FIELD_NULLABLE("fleet_id", "ll", fleetId, true);
		MYSQL_ADD_FIELD("submit_receive_flag", "i", submitReceiveFlag);
		MYSQL_ADD_FIELD("receive_amount", "d", receiveAmount);
		MYSQL_ADD_FIELD("payable_amount", "d", payableAmount);
		MYSQL_ADD_FIELD("salary_amount", "d", salaryAmount);
		MYSQL_ADD_FIELD("car_cost_amount", "d", carCostAmount);
		MYSQL_ADD_FIELD("paid_amount", "d", paidAmount);
		MYSQL_ADD_FIELD_NULLABLE("profit_amount", "d", profitAmount, true);
		MYSQL_ADD_FIELD("payable_cash_amount", "d", payableCashAmount);
		MYSQL_ADD_FIELD("cash_pay_status", "i", cashPayStatus);
		MYSQL_ADD_FIELD("payable_oil_card_amount", "d", payableOilCardAmount);
		MYSQL_ADD_FIELD("oil_card_pay_status", "i", oilCardPayStatus);
		MYSQL_ADD_FIELD("pay_status", "i", payStatus);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("deliver_goods_time", "dt", deliverGoodsTime, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_goods_time", "dt", receiveGoodsTime, true);
		MYSQL_ADD_FIELD_NULLABLE("load_pound_list_quantity", "d", loadPoundListQuantity, true);
		MYSQL_ADD_FIELD_NULLABLE("unload_pound_list_quantity", "d", unloadPoundListQuantity, true);
		MYSQL_ADD_FIELD_NULLABLE("sign_pound_list_quantity", "d", signPoundListQuantity, true);
		MYSQL_ADD_FIELD("load_time", "dt", loadTime);
		MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
		MYSQL_ADD_FIELD_NULLABLE("complete_time", "dt", completeTime, true);
		MYSQL_ADD_FIELD_NULLABLE("route_name", "s", routeName, true);
		MYSQL_ADD_FIELD("distance", "ll", distance);
		MYSQL_ADD_FIELD_NULLABLE("receipt_attachment", "s", receiptAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("truck_order_attachment", "s", truckOrderAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("business_date", "dt", businessDate, true);
		MYSQL_ADD_FIELD("transport_mode", "i", transportMode);
		MYSQL_ADD_FIELD_NULLABLE("flow_instance_id", "ll", flowInstanceId, true);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<WaybillDO> PtrWaybillDO;

#endif // !_WAYBILL_DO_H_
