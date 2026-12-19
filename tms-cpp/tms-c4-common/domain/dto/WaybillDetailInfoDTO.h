#pragma once
#ifndef _WAYBILL_DETAIL_INFO_DTO_H_
#define _WAYBILL_DETAIL_INFO_DTO_H_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillGoodsDTO : public oatpp::DTO
{
    DTO_INIT(WaybillGoodsDTO, DTO);

    API_DTO_FIELD_DEFAULT(String, goodsType, ZH_WORDS_GETTER("home.waybill_detail.goods_type"));
    API_DTO_FIELD_DEFAULT(String, goodsName, ZH_WORDS_GETTER("home.waybill_detail.goods_name"));
    API_DTO_FIELD_DEFAULT(Float64, goodsQuantity, ZH_WORDS_GETTER("home.waybill_detail.goods_quantity"));
    API_DTO_FIELD_DEFAULT(Int32, goodsUnit, ZH_WORDS_GETTER("home.waybill_detail.goods_unit"));
    API_DTO_FIELD_DEFAULT(String, goodsUnitName, ZH_WORDS_GETTER("home.waybill_detail.goods_unit_name"));
public:
    std::string validate()
    {
        if (!goodsType || goodsType->empty())
        {
            return "goodsType invalidate.";
        }

        if (!goodsName || goodsName->empty())
        {
            return "goodsName invalidate.";
        }

        if (!goodsQuantity || goodsQuantity <= 0)
        {
            return "goodsQuantity invalidate.";
        }

        if (!goodsUnit || goodsUnit <= 0)
        {
            return "goodsUnit invalidate.";
        }

        return "";
    }
};

class WaybillRouteDTO : public oatpp::DTO
{
    DTO_INIT(WaybillRouteDTO, DTO);

    API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("home.waybill_detail.route_type"));
    API_DTO_FIELD_DEFAULT(String, provinceName, ZH_WORDS_GETTER("home.waybill_detail.province_name"));
    API_DTO_FIELD_DEFAULT(String, cityName, ZH_WORDS_GETTER("home.waybill_detail.city_name"));
    API_DTO_FIELD_DEFAULT(String, districtName, ZH_WORDS_GETTER("home.waybill_detail.district_name"));
    API_DTO_FIELD_DEFAULT(String, address, ZH_WORDS_GETTER("home.waybill_detail.address"));
    API_DTO_FIELD_DEFAULT(String, contactName, ZH_WORDS_GETTER("home.waybill_detail.contact_name"));
    API_DTO_FIELD_DEFAULT(String, contactPhone, ZH_WORDS_GETTER("home.waybill_detail.contact_phone"));
    API_DTO_FIELD_DEFAULT(Float64, longitude, ZH_WORDS_GETTER("home.waybill_detail.longitude"));
    API_DTO_FIELD_DEFAULT(Float64, latitude, ZH_WORDS_GETTER("home.waybill_detail.latitude"));
public:
    std::string validate()
    {
        if (!type || type <= 0)
        {
            return "route type invalidate.";
        }

        return "";
    }
};

class WaybillDetailInfoDTO : public oatpp::DTO
{
    DTO_INIT(WaybillDetailInfoDTO, DTO);

    API_DTO_FIELD_DEFAULT(Int64, waybill_id, ZH_WORDS_GETTER("home.waybill_detail.waybill_id"));
    API_DTO_FIELD_DEFAULT(String, waybill_number, ZH_WORDS_GETTER("home.waybill_detail.waybill_number"));
    API_DTO_FIELD_DEFAULT(Int32, split_transport_flag, ZH_WORDS_GETTER("home.waybill_detail.split_transport_flag"));
    API_DTO_FIELD_DEFAULT(Int64, order_id, ZH_WORDS_GETTER("home.waybill_detail.order_id"));
    API_DTO_FIELD_DEFAULT(String, orderNumber, ZH_WORDS_GETTER("home.waybill_detail.order_number"));
    API_DTO_FIELD_DEFAULT(Int64, shipper_id, ZH_WORDS_GETTER("home.waybill_detail.shipper_id"));
    API_DTO_FIELD_DEFAULT(Int64, enterprise_id, ZH_WORDS_GETTER("home.waybill_detail.enterprise_id"));
    API_DTO_FIELD_DEFAULT(Int32, order_type, ZH_WORDS_GETTER("home.waybill_detail.order_type"));
    API_DTO_FIELD_DEFAULT(Float64, tax_point, ZH_WORDS_GETTER("home.waybill_detail.tax_point"));
    API_DTO_FIELD_DEFAULT(Int64, nft_enterprise_id, ZH_WORDS_GETTER("home.waybill_detail.nft_enterprise_id"));
    API_DTO_FIELD_DEFAULT(String, lead_seal_number, ZH_WORDS_GETTER("home.waybill_detail.lead_seal_number"));
    API_DTO_FIELD_DEFAULT(String, container_number, ZH_WORDS_GETTER("home.waybill_detail.container_number"));
    API_DTO_FIELD_DEFAULT(Int32, waybill_status, ZH_WORDS_GETTER("home.waybill_detail.waybill_status"));
    API_DTO_FIELD_DEFAULT(String, waybillStatusName, ZH_WORDS_GETTER("home.waybill_detail.waybill_status_name"));
    API_DTO_FIELD_DEFAULT(Boolean, isReadonly, ZH_WORDS_GETTER("home.waybill_detail.is_readonly"));
    API_DTO_FIELD_DEFAULT(Int32, audit_status, ZH_WORDS_GETTER("home.waybill_detail.audit_status"));
    API_DTO_FIELD_DEFAULT(Int32, settle_type, ZH_WORDS_GETTER("home.waybill_detail.settle_type"));
    API_DTO_FIELD_DEFAULT(Int32, settle_mode, ZH_WORDS_GETTER("home.waybill_detail.settle_mode"));
    API_DTO_FIELD_DEFAULT(Int64, driver_id, ZH_WORDS_GETTER("home.waybill_detail.driver_id"));
    API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("home.waybill_detail.driver_name"));
    API_DTO_FIELD_DEFAULT(String, driverTelephone, ZH_WORDS_GETTER("home.waybill_detail.driver_telephone"));
    API_DTO_FIELD_DEFAULT(Int64, vehicle_id, ZH_WORDS_GETTER("home.waybill_detail.vehicle_id"));
    API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("home.waybill_detail.vehicle_number"));
    API_DTO_FIELD_DEFAULT(Int64, fleet_id, ZH_WORDS_GETTER("home.waybill_detail.fleet_id"));
    API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("home.waybill_detail.fleet_name"));
    API_DTO_FIELD_DEFAULT(Int32, submit_receive_flag, ZH_WORDS_GETTER("home.waybill_detail.submit_receive_flag"));
    API_DTO_FIELD_DEFAULT(Float64, receive_amount, ZH_WORDS_GETTER("home.waybill_detail.receive_amount"));
    API_DTO_FIELD_DEFAULT(Float64, payable_amount, ZH_WORDS_GETTER("home.waybill_detail.payable_amount"));
    API_DTO_FIELD_DEFAULT(Float64, salary_amount, ZH_WORDS_GETTER("home.waybill_detail.salary_amount"));
    API_DTO_FIELD_DEFAULT(Float64, car_cost_amount, ZH_WORDS_GETTER("home.waybill_detail.car_cost_amount"));
    API_DTO_FIELD_DEFAULT(Float64, paid_amount, ZH_WORDS_GETTER("home.waybill_detail.paid_amount"));
    API_DTO_FIELD_DEFAULT(Float64, profit_amount, ZH_WORDS_GETTER("home.waybill_detail.profit_amount"));
    API_DTO_FIELD_DEFAULT(Float64, payable_cash_amount, ZH_WORDS_GETTER("home.waybill_detail.payable_cash_amount"));
    API_DTO_FIELD_DEFAULT(Int32, cash_pay_status, ZH_WORDS_GETTER("home.waybill_detail.cash_pay_status"));
    API_DTO_FIELD_DEFAULT(Float64, payable_oil_card_amount, ZH_WORDS_GETTER("home.waybill_detail.payable_oil_card_amount"));
    API_DTO_FIELD_DEFAULT(Int32, oil_card_pay_status, ZH_WORDS_GETTER("home.waybill_detail.oil_card_pay_status"));
    API_DTO_FIELD_DEFAULT(Int32, pay_status, ZH_WORDS_GETTER("home.waybill_detail.pay_status"));
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("home.waybill_detail.remark"));
    API_DTO_FIELD_DEFAULT(String, deliver_goods_time, ZH_WORDS_GETTER("home.waybill_detail.deliver_goods_time"));
    API_DTO_FIELD_DEFAULT(String, receive_goods_time, ZH_WORDS_GETTER("home.waybill_detail.receive_goods_time"));
    API_DTO_FIELD_DEFAULT(Float64, load_pound_list_quantity, ZH_WORDS_GETTER("home.waybill_detail.load_pound_list_quantity"));
    API_DTO_FIELD_DEFAULT(Float64, unload_pound_list_quantity, ZH_WORDS_GETTER("home.waybill_detail.unload_pound_list_quantity"));
    API_DTO_FIELD_DEFAULT(Float64, sign_pound_list_quantity, ZH_WORDS_GETTER("home.waybill_detail.sign_pound_list_quantity"));
    API_DTO_FIELD_DEFAULT(String, load_time, ZH_WORDS_GETTER("home.waybill_detail.load_time"));
    API_DTO_FIELD_DEFAULT(String, unload_time, ZH_WORDS_GETTER("home.waybill_detail.unload_time"));
    API_DTO_FIELD_DEFAULT(String, complete_time, ZH_WORDS_GETTER("home.waybill_detail.complete_time"));
    API_DTO_FIELD_DEFAULT(String, route_name, ZH_WORDS_GETTER("home.waybill_detail.route_name"));
    API_DTO_FIELD_DEFAULT(Int64, distance, ZH_WORDS_GETTER("home.waybill_detail.distance"));
    API_DTO_FIELD_DEFAULT(String, receipt_attachment, ZH_WORDS_GETTER("home.waybill_detail.receipt_attachment"));
    API_DTO_FIELD_DEFAULT(String, truck_order_attachment, ZH_WORDS_GETTER("home.waybill_detail.truck_order_attachment"));
    API_DTO_FIELD_DEFAULT(String, business_date, ZH_WORDS_GETTER("home.waybill_detail.business_date"));
    API_DTO_FIELD_DEFAULT(Int32, transport_mode, ZH_WORDS_GETTER("home.waybill_detail.transport_mode"));
    API_DTO_FIELD_DEFAULT(Int64, flow_instance_id, ZH_WORDS_GETTER("home.waybill_detail.flow_instance_id"));
    API_DTO_FIELD_DEFAULT(Int64, create_user_id, ZH_WORDS_GETTER("home.waybill_detail.create_user_id"));
    API_DTO_FIELD_DEFAULT(String, create_user_name, ZH_WORDS_GETTER("home.waybill_detail.create_user_name"));
    API_DTO_FIELD_DEFAULT(String, create_time, ZH_WORDS_GETTER("home.waybill_detail.create_time"));
    API_DTO_FIELD_DEFAULT(String, update_time, ZH_WORDS_GETTER("home.waybill_detail.update_time"));
    API_DTO_FIELD_DEFAULT(List<WaybillGoodsDTO::Wrapper>, goods, ZH_WORDS_GETTER("home.waybill_detail.goods"));
    API_DTO_FIELD_DEFAULT(List<WaybillRouteDTO::Wrapper>, route, ZH_WORDS_GETTER("home.waybill_detail.route"));
public:
    std::string validate()
    {
        if (!waybill_id || waybill_id <= 0)
        {
            return "waybill_id invalidate.";
        }

        if (!waybill_number || waybill_number->empty())
        {
            return "waybill_number invalidate.";
        }

        if (!waybill_status)
        {
            return "waybill_status invalidate.";
        }

        const auto status = waybill_status.getValue(0);
        if (status != 10 && status != 20 && status != 30 && status != 50)
        {
            return "waybill_status invalidate.";
        }

        if (!goods)
        {
            return "goods invalidate.";
        }

        if (!route)
        {
            return "route invalidate.";
        }

        for (auto item : *goods)
        {
            if (!item)
            {
                return "goods item invalidate.";
            }

            std::string error = item->validate();
            if (!error.empty())
            {
                return error;
            }
        }

        for (auto item : *route)
        {
            if (!item)
            {
                return "route item invalidate.";
            }

            std::string error = item->validate();
            if (!error.empty())
            {
                return error;
            }
        }

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_DETAIL_INFO_DTO_H_
