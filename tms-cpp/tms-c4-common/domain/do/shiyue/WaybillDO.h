#pragma once
#ifndef _WAYBILL_DO_
#define _WAYBILL_DO_

#include "../DoInclude.h"
#include <cstdint>

class WaybillDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::string, waybillNumber, WaybillNumber);
    MYSQL_SYNTHESIZE(int, splitTransportFlag, SplitTransportFlag);
    MYSQL_SYNTHESIZE(std::int64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::int64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int, orderType, OrderType);
    MYSQL_SYNTHESIZE(double, taxPoint, TaxPoint);
    MYSQL_SYNTHESIZE(std::int64_t, nftEnterpriseId, NftEnterpriseId);
    MYSQL_SYNTHESIZE(std::string, leadSealNumber, LeadSealNumber);
    MYSQL_SYNTHESIZE(std::string, containerNumber, ContainerNumber);
    MYSQL_SYNTHESIZE(int, waybillStatus, WaybillStatus);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(int, settleType, SettleType);
    MYSQL_SYNTHESIZE(int, settleMode, SettleMode);
    MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::int64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(std::int64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(int, submitReceiveFlag, SubmitReceiveFlag);
    MYSQL_SYNTHESIZE(double, receiveAmount, ReceiveAmount);
    MYSQL_SYNTHESIZE(double, payableAmount, PayableAmount);
    MYSQL_SYNTHESIZE(double, salaryAmount, SalaryAmount);
    MYSQL_SYNTHESIZE(double, carCostAmount, CarCostAmount);
    MYSQL_SYNTHESIZE(double, paidAmount, PaidAmount);
    MYSQL_SYNTHESIZE(double, profitAmount, ProfitAmount);
    MYSQL_SYNTHESIZE(double, payableCashAmount, PayableCashAmount);
    MYSQL_SYNTHESIZE(int, cashPayStatus, CashPayStatus);
    MYSQL_SYNTHESIZE(double, payableOilCardAmount, PayableOilCardAmount);
    MYSQL_SYNTHESIZE(int, oilCardPayStatus, OilCardPayStatus);
    MYSQL_SYNTHESIZE(int, payStatus, PayStatus);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, deliverGoodsTime, DeliverGoodsTime);
    MYSQL_SYNTHESIZE(std::string, receiveGoodsTime, ReceiveGoodsTime);
    MYSQL_SYNTHESIZE(double, loadPoundListQuantity, LoadPoundListQuantity);
    MYSQL_SYNTHESIZE(double, unloadPoundListQuantity, UnloadPoundListQuantity);
    MYSQL_SYNTHESIZE(double, signPoundListQuantity, SignPoundListQuantity);
    MYSQL_SYNTHESIZE(std::string, loadTime, LoadTime);
    MYSQL_SYNTHESIZE(std::string, unloadTime, UnloadTime);
    MYSQL_SYNTHESIZE(std::string, completeTime, CompleteTime);
    MYSQL_SYNTHESIZE(std::string, routeName, RouteName);
    MYSQL_SYNTHESIZE(std::int64_t, distance, Distance);
    MYSQL_SYNTHESIZE(std::string, receiptAttachment, ReceiptAttachment);
    MYSQL_SYNTHESIZE(std::string, truckOrderAttachment, TruckOrderAttachment);
    MYSQL_SYNTHESIZE(std::string, businessDate, BusinessDate);
    MYSQL_SYNTHESIZE(int, transportMode, TransportMode);
    MYSQL_SYNTHESIZE(std::int64_t, flowInstanceId, FlowInstanceId);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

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

    WaybillDO(WaybillDO&&) = delete;
    WaybillDO& operator=(WaybillDO&&) = delete;
};

using PtrWaybillDO = std::shared_ptr<WaybillDO>;

#endif
