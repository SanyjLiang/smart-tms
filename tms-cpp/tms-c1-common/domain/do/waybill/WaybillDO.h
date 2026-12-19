#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2025/11/24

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
#include <cstdint>
#include "../DoInclude.h"

class WaybillDO : public BaseDO {
    // 运单基本信息、状态和关联对象
    MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::string, waybillNumber, WaybillNumber);
    MYSQL_SYNTHESIZE(std::int32_t, splitTransportFlag, SplitTransportFlag);
    MYSQL_SYNTHESIZE(std::int64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::int64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::int32_t, orderType, OrderType);
    MYSQL_SYNTHESIZE(std::string, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(std::int64_t, nftEnterpriseId, NftEnterpriseId);
    MYSQL_SYNTHESIZE(std::string, leadSealNumber, LeadSealNumber);
    MYSQL_SYNTHESIZE(std::string, containerNumber, ContainerNumber);
    MYSQL_SYNTHESIZE(std::int32_t, waybillStatus, WaybillStatus);
    MYSQL_SYNTHESIZE(std::int32_t, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::int32_t, settleType, SettleType);
    MYSQL_SYNTHESIZE(std::int32_t, settleMode, SettleMode);
    MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::int64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(std::int64_t, fleetId, FleetId);

    // 应收、应付和付款状态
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

    // 运输时间、磅重、路线和随单附件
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
    MYSQL_SYNTHESIZE(std::int64_t, flowInstanceId, FlowInstanceId);

    // 创建和更新信息
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    WaybillDO() : BaseDO("t_waybill") {
        MYSQL_ADD_FIELD_PK("waybill_id", "ll", waybillId);
        MYSQL_ADD_FIELD_NULLABLE("waybill_number", "s", waybillNumber, false);
        MYSQL_ADD_FIELD_NULLABLE("split_transport_flag", "i", splitTransportFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("order_id", "ll", orderId, false);
        MYSQL_ADD_FIELD_NULLABLE("shipper_id", "ll", shipperId, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
        MYSQL_ADD_FIELD_NULLABLE("tax_point", "s", taxPoint, false);
        MYSQL_ADD_FIELD("nft_enterprise_id", "ll", nftEnterpriseId);
        MYSQL_ADD_FIELD("lead_seal_number", "s", leadSealNumber);
        MYSQL_ADD_FIELD("container_number", "s", containerNumber);
        MYSQL_ADD_FIELD_NULLABLE("waybill_status", "i", waybillStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("settle_type", "i", settleType, false);
        MYSQL_ADD_FIELD("settle_mode", "i", settleMode);
        MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
        MYSQL_ADD_FIELD("fleet_id", "ll", fleetId);

        MYSQL_ADD_FIELD_NULLABLE("submit_receive_flag", "i", submitReceiveFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("receive_amount", "s", receiveAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("payable_amount", "s", payableAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("salary_amount", "s", salaryAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("car_cost_amount", "s", carCostAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("paid_amount", "s", paidAmount, false);
        MYSQL_ADD_FIELD("profit_amount", "s", profitAmount);
        MYSQL_ADD_FIELD_NULLABLE("payable_cash_amount", "s", payableCashAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("cash_pay_status", "i", cashPayStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("payable_oil_card_amount", "s", payableOilCardAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("oil_card_pay_status", "i", oilCardPayStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("pay_status", "i", payStatus, false);

        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("deliver_goods_time", "dt", deliverGoodsTime);
        MYSQL_ADD_FIELD("receive_goods_time", "dt", receiveGoodsTime);
        MYSQL_ADD_FIELD("load_pound_list_quantity", "s", loadPoundListQuantity);
        MYSQL_ADD_FIELD("unload_pound_list_quantity", "s", unloadPoundListQuantity);
        MYSQL_ADD_FIELD("sign_pound_list_quantity", "s", signPoundListQuantity);
        MYSQL_ADD_FIELD_NULLABLE("load_time", "dt", loadTime, false);
        MYSQL_ADD_FIELD("unload_time", "dt", unloadTime);
        MYSQL_ADD_FIELD("complete_time", "dt", completeTime);
        MYSQL_ADD_FIELD("route_name", "s", routeName);
        MYSQL_ADD_FIELD_NULLABLE("distance", "ll", distance, false);
        MYSQL_ADD_FIELD("receipt_attachment", "s", receiptAttachment);
        MYSQL_ADD_FIELD("truck_order_attachment", "s", truckOrderAttachment);
        MYSQL_ADD_FIELD("business_date", "dt", businessDate);
        MYSQL_ADD_FIELD_NULLABLE("transport_mode", "i", transportMode, false);
        MYSQL_ADD_FIELD("flow_instance_id", "ll", flowInstanceId);

        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }
};

typedef std::shared_ptr<WaybillDO> PtrWaybillDO;
