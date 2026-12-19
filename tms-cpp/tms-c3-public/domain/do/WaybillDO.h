#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/24 19:50:00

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
#ifndef _WAYBILL_DO_
#define _WAYBILL_DO_

#include <cstdint>
#include "DoInclude.h"

/**
 * Waybill database entity, mapped from table t_waybill.
 */
class WaybillDO : public BaseDO
{
	// Waybill unique id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Waybill number (varchar 100)
	MYSQL_SYNTHESIZE(string, waybillNumber, WaybillNumber);
	// Whether the transport is split (tinyint)
	MYSQL_SYNTHESIZE(int, splitTransportFlag, SplitTransportFlag);
	// Order id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, orderId, OrderId);
	// Shipper id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, shipperId, ShipperId);
	// Enterprise id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Waybill type: 1 normal, 2 network, 3 unions (tinyint)
	MYSQL_SYNTHESIZE(int, orderType, OrderType);
	// Tax point (decimal 20,4)
	MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
	// Network freight enterprise id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, nftEnterpriseId, NftEnterpriseId);
	// Lead seal number (varchar 1000)
	MYSQL_SYNTHESIZE(string, leadSealNumber, LeadSealNumber);
	// Container number (varchar 1000)
	MYSQL_SYNTHESIZE(string, containerNumber, ContainerNumber);
	// Waybill status: 10 waiting, 20 transporting, 30 finished, 50 canceled (int)
	MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
	// Audit status (int)
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Settlement type: 10 driver, 20 fleet (tinyint)
	MYSQL_SYNTHESIZE(int, settleType, SettleType);
	// Settlement mode: 10 cash on delivery, 20 monthly (tinyint)
	MYSQL_SYNTHESIZE(int, settleMode, SettleMode);
	// Driver id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	// Vehicle id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// Fleet id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
	// Whether the receivable account has been submitted (tinyint)
	MYSQL_SYNTHESIZE(int, submitReceiveFlag, SubmitReceiveFlag);
	// Total receivable amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, receiveAmount, ReceiveAmount);
	// Total payable amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, payableAmount, PayableAmount);
	// Salary amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, salaryAmount, SalaryAmount);
	// Vehicle cost amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, carCostAmount, CarCostAmount);
	// Paid amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, paidAmount, PaidAmount);
	// Profit amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, profitAmount, ProfitAmount);
	// Payable cash amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, payableCashAmount, PayableCashAmount);
	// Cash pay status (tinyint)
	MYSQL_SYNTHESIZE(int, cashPayStatus, CashPayStatus);
	// Payable oil card amount (decimal 20,4)
	MYSQL_SYNTHESIZE(double, payableOilCardAmount, PayableOilCardAmount);
	// Oil card pay status (tinyint)
	MYSQL_SYNTHESIZE(int, oilCardPayStatus, OilCardPayStatus);
	// Pay status (tinyint)
	MYSQL_SYNTHESIZE(int, payStatus, PayStatus);
	// Remark (text)
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Deliver goods time (datetime)
	MYSQL_SYNTHESIZE(string, deliverGoodsTime, DeliverGoodsTime);
	// Receive goods time (datetime)
	MYSQL_SYNTHESIZE(string, receiveGoodsTime, ReceiveGoodsTime);
	// Load pound list quantity (decimal 20,3)
	MYSQL_SYNTHESIZE(double, loadPoundListQuantity, LoadPoundListQuantity);
	// Unload pound list quantity (decimal 20,3)
	MYSQL_SYNTHESIZE(double, unloadPoundListQuantity, UnloadPoundListQuantity);
	// Sign pound list quantity (decimal 20,3)
	MYSQL_SYNTHESIZE(double, signPoundListQuantity, SignPoundListQuantity);
	// Load or unload time (datetime)
	MYSQL_SYNTHESIZE(string, loadTime, LoadTime);
	// Unload time (datetime)
	MYSQL_SYNTHESIZE(string, unloadTime, UnloadTime);
	// Complete time (datetime)
	MYSQL_SYNTHESIZE(string, completeTime, CompleteTime);
	// Route name (varchar 200)
	MYSQL_SYNTHESIZE(string, routeName, RouteName);
	// Transport distance (bigint)
	MYSQL_SYNTHESIZE(int64_t, distance, Distance);
	// Receipt attachment (varchar 1000)
	MYSQL_SYNTHESIZE(string, receiptAttachment, ReceiptAttachment);
	// Truck order attachment (varchar 100)
	MYSQL_SYNTHESIZE(string, truckOrderAttachment, TruckOrderAttachment);
	// Business date, the bill month (datetime)
	MYSQL_SYNTHESIZE(string, businessDate, BusinessDate);
	// Transport mode: 10 long haul, 20 inner short haul, 30 outer short haul (int)
	MYSQL_SYNTHESIZE(int, transportMode, TransportMode);
	// Flow instance id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, flowInstanceId, FlowInstanceId);
	// Creator id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator name (varchar 50)
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create time (datetime)
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time (datetime)
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	WaybillDO() : BaseDO("t_waybill")
	{
		MYSQL_ADD_FIELD_PK("waybill_id", "ull", waybillId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_number", "s", waybillNumber, false);
		MYSQL_ADD_FIELD_NULLABLE("split_transport_flag", "i", splitTransportFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("order_id", "ull", orderId, false);
		MYSQL_ADD_FIELD_NULLABLE("shipper_id", "ull", shipperId, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
		MYSQL_ADD_FIELD_NULLABLE("tax_point", "d", taxPoint, false);
		MYSQL_ADD_FIELD("nft_enterprise_id", "ull", nftEnterpriseId);
		MYSQL_ADD_FIELD("lead_seal_number", "s", leadSealNumber);
		MYSQL_ADD_FIELD("container_number", "s", containerNumber);
		MYSQL_ADD_FIELD_NULLABLE("waybill_status", "i", waybillStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("settle_type", "i", settleType, false);
		MYSQL_ADD_FIELD("settle_mode", "i", settleMode);
		MYSQL_ADD_FIELD_NULLABLE("driver_id", "ull", driverId, false);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ull", vehicleId, false);
		MYSQL_ADD_FIELD("fleet_id", "ull", fleetId);
		MYSQL_ADD_FIELD_NULLABLE("submit_receive_flag", "i", submitReceiveFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("receive_amount", "d", receiveAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("payable_amount", "d", payableAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("salary_amount", "d", salaryAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("car_cost_amount", "d", carCostAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("paid_amount", "d", paidAmount, false);
		MYSQL_ADD_FIELD("profit_amount", "d", profitAmount);
		MYSQL_ADD_FIELD_NULLABLE("payable_cash_amount", "d", payableCashAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("cash_pay_status", "i", cashPayStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("payable_oil_card_amount", "d", payableOilCardAmount, false);
		MYSQL_ADD_FIELD_NULLABLE("oil_card_pay_status", "i", oilCardPayStatus, false);
		MYSQL_ADD_FIELD_NULLABLE("pay_status", "i", payStatus, false);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("deliver_goods_time", "dt", deliverGoodsTime);
		MYSQL_ADD_FIELD("receive_goods_time", "dt", receiveGoodsTime);
		MYSQL_ADD_FIELD("load_pound_list_quantity", "d", loadPoundListQuantity);
		MYSQL_ADD_FIELD("unload_pound_list_quantity", "d", unloadPoundListQuantity);
		MYSQL_ADD_FIELD("sign_pound_list_quantity", "d", signPoundListQuantity);
		MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, false);
		MYSQL_ADD_FIELD("unload_time", "dt", unloadTime);
		MYSQL_ADD_FIELD("complete_time", "dt", completeTime);
		MYSQL_ADD_FIELD("route_name", "s", routeName);
		MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, false);
		MYSQL_ADD_FIELD("receipt_attachment", "s", receiptAttachment);
		MYSQL_ADD_FIELD("truck_order_attachment", "s", truckOrderAttachment);
		MYSQL_ADD_FIELD("business_date", "dt", businessDate);
		MYSQL_ADD_FIELD_NULLABLE("transport_mode", "i", transportMode, false);
		MYSQL_ADD_FIELD("flow_instance_id", "ull", flowInstanceId);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

// Smart pointer alias of the waybill entity
typedef std::shared_ptr<WaybillDO> PtrWaybillDO;

#endif // !_WAYBILL_DO_
