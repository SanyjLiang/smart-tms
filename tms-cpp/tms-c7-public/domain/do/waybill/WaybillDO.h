#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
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
#include "../DoInclude.h"
#include <cstdint>

class WaybillDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::uint64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::string, waybillNumber, WaybillNumber);
    MYSQL_SYNTHESIZE(std::int32_t, splitTransportFlag, SplitTransportFlag);
    MYSQL_SYNTHESIZE(std::uint64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::uint64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(std::uint64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::int32_t, orderType, OrderType);
    MYSQL_SYNTHESIZE(std::string, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(std::uint64_t, nftEnterpriseId, NftEnterpriseId);
    MYSQL_SYNTHESIZE(std::string, leadSealNumber, LeadSealNumber);
    MYSQL_SYNTHESIZE(std::string, containerNumber, ContainerNumber);
    MYSQL_SYNTHESIZE(std::int32_t, waybillStatus, WaybillStatus);
    MYSQL_SYNTHESIZE(std::int32_t, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::int32_t, settleType, SettleType);
    MYSQL_SYNTHESIZE(std::int32_t, settleMode, SettleMode);
    MYSQL_SYNTHESIZE(std::uint64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::uint64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(std::uint64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(std::int32_t, submitReceiveFlag, SubmitReceiveFlag);
    MYSQL_SYNTHESIZE(std::string, receiveAmount, ReceiveAmount);
    MYSQL_SYNTHESIZE(std::string, payableAmount, PayableAmount);
    MYSQL_SYNTHESIZE(std::string, salaryAmount, SalaryAmount);
    MYSQL_SYNTHESIZE(std::string, carCostAmount, CarCostAmount);
    MYSQL_SYNTHESIZE(std::string, paidAmount, PaidAmount);
    MYSQL_SYNTHESIZE(std::string, profitAmount, ProfitAmount);
    MYSQL_SYNTHESIZE(std::string, payableCashAmount, PayableCashAmount);
    MYSQL_SYNTHESIZE(std::int32_t, cashPayStatus, CashPayStatus);
    MYSQL_SYNTHESIZE(std::string, payableOilCardAmount, PayableOilCardAmount);
    MYSQL_SYNTHESIZE(std::int32_t, oilCardPayStatus, OilCardPayStatus);
    MYSQL_SYNTHESIZE(std::int32_t, payStatus, PayStatus);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, deliverGoodsTime, DeliverGoodsTime);
    MYSQL_SYNTHESIZE(std::string, receiveGoodsTime, ReceiveGoodsTime);
    MYSQL_SYNTHESIZE(std::string, loadPoundListQuantity, LoadPoundListQuantity);
    MYSQL_SYNTHESIZE(std::string, unloadPoundListQuantity, UnloadPoundListQuantity);
    MYSQL_SYNTHESIZE(std::string, signPoundListQuantity, SignPoundListQuantity);
    MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
    MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
    MYSQL_SYNTHESIZE(std::string, completeTime, CompleteTime);
    MYSQL_SYNTHESIZE(std::string, routeName, RouteName);
    MYSQL_SYNTHESIZE(std::int64_t, distance, Distance);
    MYSQL_SYNTHESIZE(std::string, receiptAttachment, ReceiptAttachment);
    MYSQL_SYNTHESIZE(std::string, truckOrderAttachment, TruckOrderAttachment);
    MYSQL_SYNTHESIZE(std::string, businessDate, BusinessDate);
    MYSQL_SYNTHESIZE(std::int32_t, transportMode, TransportMode);
    MYSQL_SYNTHESIZE(std::uint64_t, flowInstanceId, FlowInstanceId);
    MYSQL_SYNTHESIZE(std::uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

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
        MYSQL_ADD_FIELD_NULLABLE("tax_point", "s", taxPoint, false);
        MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ull", nftEnterpriseId, true);
        MYSQL_ADD_FIELD_NULLABLE("lead_seal_number", "s", leadSealNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("container_number", "s", containerNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("waybill_status", "i", waybillStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("settle_type", "i", settleType, false);
        MYSQL_ADD_FIELD_NULLABLE("settle_mode", "i", settleMode, true);
        MYSQL_ADD_FIELD_NULLABLE("driver_id", "ull", driverId, false);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ull", vehicleId, false);
        MYSQL_ADD_FIELD_NULLABLE("fleet_id", "ull", fleetId, true);
        MYSQL_ADD_FIELD_NULLABLE("submit_receive_flag", "i", submitReceiveFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("receive_amount", "s", receiveAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("payable_amount", "s", payableAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("salary_amount", "s", salaryAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("car_cost_amount", "s", carCostAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("paid_amount", "s", paidAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("profit_amount", "s", profitAmount, true);
        MYSQL_ADD_FIELD_NULLABLE("payable_cash_amount", "s", payableCashAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("cash_pay_status", "i", cashPayStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("payable_oil_card_amount", "s", payableOilCardAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("oil_card_pay_status", "i", oilCardPayStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("pay_status", "i", payStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("deliver_goods_time", "dt", deliverGoodsTime, true);
        MYSQL_ADD_FIELD_NULLABLE("receive_goods_time", "dt", receiveGoodsTime, true);
        MYSQL_ADD_FIELD_NULLABLE("load_pound_list_quantity", "s", loadPoundListQuantity, true);
        MYSQL_ADD_FIELD_NULLABLE("unload_pound_list_quantity", "s", unloadPoundListQuantity, true);
        MYSQL_ADD_FIELD_NULLABLE("sign_pound_list_quantity", "s", signPoundListQuantity, true);
        MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, false);
        MYSQL_ADD_FIELD_NULLABLE("unload_time", "dt", unloadTime, true);
        MYSQL_ADD_FIELD_NULLABLE("complete_time", "dt", completeTime, true);
        MYSQL_ADD_FIELD_NULLABLE("route_name", "s", routeName, true);
        MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, false);
        MYSQL_ADD_FIELD_NULLABLE("receipt_attachment", "s", receiptAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("truck_order_attachment", "s", truckOrderAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("business_date", "dt", businessDate, true);
        MYSQL_ADD_FIELD_NULLABLE("transport_mode", "i", transportMode, false);
        MYSQL_ADD_FIELD_NULLABLE("flow_instance_id", "ull", flowInstanceId, true);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }

    WaybillDO(WaybillDO&&) = delete;
    WaybillDO& operator=(WaybillDO&&) = delete;
};

using PtrWaybillDO = std::shared_ptr<WaybillDO>;
