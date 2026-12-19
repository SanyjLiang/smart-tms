#pragma once
#ifndef _WAYBILL_DETAIL_DO_
#define _WAYBILL_DETAIL_DO_

#include "WaybillDO.h"
#include <cstdint>

class WaybillDetailDO : public WaybillDO
{
    MYSQL_SYNTHESIZE(std::string, orderNumber, OrderNumber);
    MYSQL_SYNTHESIZE(std::string, driverName, DriverName);
    MYSQL_SYNTHESIZE(std::string, driverTelephone, DriverTelephone);
    MYSQL_SYNTHESIZE(std::string, vehicleNumber, VehicleNumber);
    MYSQL_SYNTHESIZE(std::string, fleetName, FleetName);
};

class WaybillGoodsDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, waybillGoodsId, WaybillGoodsId);
    MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::int64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(std::int64_t, orderGoodsId, OrderGoodsId);
    MYSQL_SYNTHESIZE(std::string, goodsType, GoodsType);
    MYSQL_SYNTHESIZE(std::string, goodsName, GoodsName);
    MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
    MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    WaybillGoodsDO() : BaseDO("t_waybill_goods")
    {
        MYSQL_ADD_FIELD_PK("waybill_goods_id", "ll", waybillGoodsId);
        MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
        MYSQL_ADD_FIELD("order_id", "ll", orderId);
        MYSQL_ADD_FIELD("order_goods_id", "ll", orderGoodsId);
        MYSQL_ADD_FIELD("goods_type", "s", goodsType);
        MYSQL_ADD_FIELD("goods_name", "s", goodsName);
        MYSQL_ADD_FIELD("goods_quantity", "d", goodsQuantity);
        MYSQL_ADD_FIELD("goods_unit", "i", goodsUnit);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }

    WaybillGoodsDO(WaybillGoodsDO&&) = delete;
    WaybillGoodsDO& operator=(WaybillGoodsDO&&) = delete;
};

class WaybillPathDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, waybillPathId, WaybillPathId);
    MYSQL_SYNTHESIZE(std::string, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(int, type, Type);
    MYSQL_SYNTHESIZE(std::string, province, Province);
    MYSQL_SYNTHESIZE(std::string, provinceName, ProvinceName);
    MYSQL_SYNTHESIZE(std::string, city, City);
    MYSQL_SYNTHESIZE(std::string, cityName, CityName);
    MYSQL_SYNTHESIZE(std::string, district, District);
    MYSQL_SYNTHESIZE(std::string, districtName, DistrictName);
    MYSQL_SYNTHESIZE(std::string, address, Address);
    MYSQL_SYNTHESIZE(std::string, contactName, ContactName);
    MYSQL_SYNTHESIZE(std::string, contactPhone, ContactPhone);
    MYSQL_SYNTHESIZE(double, longitude, Longitude);
    MYSQL_SYNTHESIZE(double, latitude, Latitude);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    WaybillPathDO() : BaseDO("t_waybill_path")
    {
        MYSQL_ADD_FIELD_PK("waybill_path_id", "ll", waybillPathId);
        MYSQL_ADD_FIELD("waybill_id", "s", waybillId);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("province", "s", province);
        MYSQL_ADD_FIELD("province_name", "s", provinceName);
        MYSQL_ADD_FIELD("city", "s", city);
        MYSQL_ADD_FIELD("city_name", "s", cityName);
        MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
        MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
        MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
        MYSQL_ADD_FIELD_NULLABLE("contact_name", "s", contactName, true);
        MYSQL_ADD_FIELD_NULLABLE("contact_phone", "s", contactPhone, true);
        MYSQL_ADD_FIELD_NULLABLE("longitude", "d", longitude, true);
        MYSQL_ADD_FIELD_NULLABLE("latitude", "d", latitude, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }

    WaybillPathDO(WaybillPathDO&&) = delete;
    WaybillPathDO& operator=(WaybillPathDO&&) = delete;
};

using PtrWaybillDetailDO = std::shared_ptr<WaybillDetailDO>;
using PtrWaybillGoodsDO = std::shared_ptr<WaybillGoodsDO>;
using PtrWaybillPathDO = std::shared_ptr<WaybillPathDO>;

#endif // !_WAYBILL_DETAIL_DO_
