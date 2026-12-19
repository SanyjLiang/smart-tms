#pragma once
#ifndef _WAYBILL_DETAIL_MAPPER_
#define _WAYBILL_DETAIL_MAPPER_

#include "Mapper.h"
#include "domain/do/shiyue/WaybillDetailDO.h"

class WaybillDetailMapper : public Mapper<PtrWaybillDetailDO>
{
private:
    static std::string getStringOrEmpty(ResultSet* resultSet, const std::string& column)
    {
        return resultSet->isNull(column) ? std::string() : resultSet->getString(column).asStdString();
    }

    static std::int64_t getInt64OrZero(ResultSet* resultSet, const std::string& column)
    {
        return resultSet->isNull(column) ? 0 : resultSet->getInt64(column);
    }

    static int getIntOrZero(ResultSet* resultSet, const std::string& column)
    {
        return resultSet->isNull(column) ? 0 : resultSet->getInt(column);
    }

    static double getDoubleOrZero(ResultSet* resultSet, const std::string& column)
    {
        return resultSet->isNull(column) ? 0.0 : resultSet->getDouble(column);
    }

public:
    PtrWaybillDetailDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillDetailDO>();
        data->setWaybillId(resultSet->getInt64("waybill_id"));
        data->setWaybillNumber(resultSet->getString("waybill_number"));
        data->setSplitTransportFlag(resultSet->getInt("split_transport_flag"));
        data->setOrderId(resultSet->getInt64("order_id"));
        data->setShipperId(resultSet->getInt64("shipper_id"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setOrderType(resultSet->getInt("order_type"));
        data->setTaxPoint(resultSet->getDouble("tax_point"));
        data->setNftEnterpriseId(getInt64OrZero(resultSet, "nft_enterprise_id"));
        data->setLeadSealNumber(getStringOrEmpty(resultSet, "lead_seal_number"));
        data->setContainerNumber(getStringOrEmpty(resultSet, "container_number"));
        data->setWaybillStatus(resultSet->getInt("waybill_status"));
        data->setAuditStatus(resultSet->getInt("audit_status"));
        data->setSettleType(resultSet->getInt("settle_type"));
        data->setSettleMode(getIntOrZero(resultSet, "settle_mode"));
        data->setDriverId(resultSet->getInt64("driver_id"));
        data->setVehicleId(resultSet->getInt64("vehicle_id"));
        data->setFleetId(getInt64OrZero(resultSet, "fleet_id"));
        data->setSubmitReceiveFlag(resultSet->getInt("submit_receive_flag"));
        data->setReceiveAmount(resultSet->getDouble("receive_amount"));
        data->setPayableAmount(resultSet->getDouble("payable_amount"));
        data->setSalaryAmount(resultSet->getDouble("salary_amount"));
        data->setCarCostAmount(resultSet->getDouble("car_cost_amount"));
        data->setPaidAmount(resultSet->getDouble("paid_amount"));
        data->setProfitAmount(getDoubleOrZero(resultSet, "profit_amount"));
        data->setPayableCashAmount(resultSet->getDouble("payable_cash_amount"));
        data->setCashPayStatus(resultSet->getInt("cash_pay_status"));
        data->setPayableOilCardAmount(resultSet->getDouble("payable_oil_card_amount"));
        data->setOilCardPayStatus(resultSet->getInt("oil_card_pay_status"));
        data->setPayStatus(resultSet->getInt("pay_status"));
        data->setRemark(getStringOrEmpty(resultSet, "remark"));
        data->setDeliverGoodsTime(getStringOrEmpty(resultSet, "deliver_goods_time"));
        data->setReceiveGoodsTime(getStringOrEmpty(resultSet, "receive_goods_time"));
        data->setLoadPoundListQuantity(getDoubleOrZero(resultSet, "load_pound_list_quantity"));
        data->setUnloadPoundListQuantity(getDoubleOrZero(resultSet, "unload_pound_list_quantity"));
        data->setSignPoundListQuantity(getDoubleOrZero(resultSet, "sign_pound_list_quantity"));
        data->setLoadTime(resultSet->getString("load_time"));
        data->setUnloadTime(getStringOrEmpty(resultSet, "unload_time"));
        data->setCompleteTime(getStringOrEmpty(resultSet, "complete_time"));
        data->setRouteName(getStringOrEmpty(resultSet, "route_name"));
        data->setDistance(resultSet->getInt64("distance"));
        data->setReceiptAttachment(getStringOrEmpty(resultSet, "receipt_attachment"));
        data->setTruckOrderAttachment(getStringOrEmpty(resultSet, "truck_order_attachment"));
        data->setBusinessDate(getStringOrEmpty(resultSet, "business_date"));
        data->setTransportMode(resultSet->getInt("transport_mode"));
        data->setFlowInstanceId(getInt64OrZero(resultSet, "flow_instance_id"));
        data->setCreateUserId(resultSet->getInt64("create_user_id"));
        data->setCreateUserName(resultSet->getString("create_user_name"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        data->setOrderNumber(getStringOrEmpty(resultSet, "order_number"));
        data->setDriverName(getStringOrEmpty(resultSet, "driver_name"));
        data->setDriverTelephone(getStringOrEmpty(resultSet, "driver_telephone"));
        data->setVehicleNumber(getStringOrEmpty(resultSet, "vehicle_number"));
        data->setFleetName(getStringOrEmpty(resultSet, "fleet_name"));
        return data;
    }
};

class WaybillGoodsMapper : public Mapper<PtrWaybillGoodsDO>
{
public:
    PtrWaybillGoodsDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillGoodsDO>();
        data->setWaybillGoodsId(resultSet->getInt64("waybill_goods_id"));
        data->setWaybillId(resultSet->getInt64("waybill_id"));
        data->setOrderId(resultSet->getInt64("order_id"));
        data->setOrderGoodsId(resultSet->getInt64("order_goods_id"));
        data->setGoodsType(resultSet->getString("goods_type"));
        data->setGoodsName(resultSet->getString("goods_name"));
        data->setGoodsQuantity(resultSet->getDouble("goods_quantity"));
        data->setGoodsUnit(resultSet->getInt("goods_unit"));
        data->setRemark(
            resultSet->isNull("remark")
                ? std::string()
                : resultSet->getString("remark").asStdString()
        );
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        return data;
    }
};

class WaybillPathMapper : public Mapper<PtrWaybillPathDO>
{
private:
    static std::string getStringOrEmpty(ResultSet* resultSet, const std::string& column)
    {
        return resultSet->isNull(column) ? std::string() : resultSet->getString(column).asStdString();
    }

public:
    PtrWaybillPathDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillPathDO>();
        data->setWaybillPathId(resultSet->getInt64("waybill_path_id"));
        data->setWaybillId(resultSet->getString("waybill_id"));
        data->setType(resultSet->getInt("type"));
        data->setProvince(resultSet->getString("province"));
        data->setProvinceName(resultSet->getString("province_name"));
        data->setCity(resultSet->getString("city"));
        data->setCityName(resultSet->getString("city_name"));
        data->setDistrict(getStringOrEmpty(resultSet, "district"));
        data->setDistrictName(getStringOrEmpty(resultSet, "district_name"));
        data->setAddress(getStringOrEmpty(resultSet, "address"));
        data->setContactName(getStringOrEmpty(resultSet, "contact_name"));
        data->setContactPhone(getStringOrEmpty(resultSet, "contact_phone"));
        data->setLongitude(resultSet->isNull("longitude") ? 0.0 : resultSet->getDouble("longitude"));
        data->setLatitude(resultSet->isNull("latitude") ? 0.0 : resultSet->getDouble("latitude"));
        data->setUpdateTime(resultSet->getString("update_time"));
        data->setCreateTime(resultSet->getString("create_time"));
        return data;
    }
};

#endif // !_WAYBILL_DETAIL_MAPPER_
