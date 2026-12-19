#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Misira
 @Date: 2026/11/27 21:45:00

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
#ifndef _ORDERMAPPER_H_
#define _ORDERMAPPER_H_

#include "Mapper.h"
#include "domain/do/order/OrderDO.h"
#include "domain/do/order/OrderGoodsDO.h"
#include "domain/do/order/OrderPathDO.h"

class OrderMapper : public Mapper<PtrOrderDO> {
public:
    PtrOrderDO mapper(ResultSet* resultSet) const override {
        auto data = std::make_shared<OrderDO>();
        // Read every value by column name so the mapping never shifts
        data->setOrderId(resultSet->getInt64("order_id"));
        data->setOrderNo(resultSet->getString("order_no"));
        data->setShipperId(resultSet->getInt64("shipper_id"));
        data->setEnterpriseId(resultSet->getInt64("enterprise_id"));
        data->setScheduleId(resultSet->getInt64("schedule_id"));
        data->setScheduleFlag(resultSet->getInt("schedule_flag"));
        data->setOrderType(resultSet->getInt("order_type"));
        data->setBusinessTypeCode(resultSet->getInt("business_type_code"));
        data->setContainerBusinessTypeId(resultSet->getInt64("container_business_type_id"));
        data->setCabinetId(resultSet->getInt64("cabinet_id"));
        data->setDistance(resultSet->getInt64("distance"));
        data->setStatus(resultSet->getInt("status"));
        data->setTaxPoint(resultSet->getInt("tax_point"));
        data->setSingleTripReceiveAmount(static_cast<double>(resultSet->getDouble("single_trip_receive_amount")));
        data->setSingleTripFreightAmount(static_cast<double>(resultSet->getDouble("single_trip_freight_amount")));
        data->setLoadTime(resultSet->getString("load_time"));
        data->setUnloadTime(resultSet->getString("unload_time"));
        data->setLatestPackingTime(resultSet->getString("latest_packing_time"));
        data->setAreaId(resultSet->getString("area_id"));
        data->setRemark(resultSet->getString("remark"));
        data->setShipperContact(resultSet->getString("shipper_contact"));
        data->setShipperOrderNumber(resultSet->getString("shipper_order_number"));
        data->setCreateUserName(resultSet->getString("create_user_name"));
        data->setCreateTime(resultSet->getString("create_time"));
        data->setUpdateTime(resultSet->getString("update_time"));
        return data;
    }
};

/**
 * 列表查询行模型：订单列 + JOIN 出来的展示列
 */
struct OrderListRow
{
    int64_t orderId{};
    std::string orderNo;
    int32_t status{};
    std::string shipperShortName;
    std::string dispatcherName;
    std::string loadTime;
    std::string unloadTime;
};
typedef std::shared_ptr<OrderListRow> PtrOrderListRow;

class OrderListRowMapper : public Mapper<PtrOrderListRow>
{
public:
    PtrOrderListRow mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<OrderListRow>();
        data->orderId = resultSet->getInt64("order_id");
        data->orderNo = resultSet->getString("order_no");
        data->status = resultSet->getInt("status");
        data->shipperShortName = resultSet->getString("shipper_name");
        data->dispatcherName = resultSet->getString("schedule_name");
        data->loadTime = resultSet->getString("load_time");
        data->unloadTime = resultSet->getString("unload_time");
        return data;
    }
};

/**
 * 货物明细映射器（t_order_goods）
 */
class OrderGoodsMapper : public Mapper<PtrOrderGoodsDO>
{
public:
    PtrOrderGoodsDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<OrderGoodsDO>();
        data->setOrderGoodsId(resultSet->getInt64("order_goods_id"));
        data->setOrderId(resultSet->getString("order_id"));
        data->setGoodsName(resultSet->getString("goods_name"));
        data->setGoodsType(resultSet->getString("goods_type"));
        data->setGoodsQuantity(resultSet->getDouble("goods_quantity"));
        data->setGoodsUnit(resultSet->getInt("goods_unit"));
        data->setRemark(resultSet->getString("remark"));
        return data;
    }
};

/**
 * 线路明细映射器（t_order_path）
 */
class OrderPathMapper : public Mapper<PtrOrderPathDO>
{
public:
    PtrOrderPathDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<OrderPathDO>();
        data->setOrderPathId(resultSet->getInt64("order_path_id"));
        data->setOrderId(resultSet->getString("order_id"));
        data->setType(resultSet->getInt("type"));
        data->setProvince(resultSet->getString("province"));
        data->setProvinceName(resultSet->getString("province_name"));
        data->setCity(resultSet->getString("city"));
        data->setCityName(resultSet->getString("city_name"));
        data->setDistrict(resultSet->getString("district"));
        data->setDistrictName(resultSet->getString("district_name"));
        data->setAddress(resultSet->getString("address"));
        data->setContactName(resultSet->getString("contact_name"));
        data->setContactPhone(resultSet->getString("contact_phone"));
        return data;
    }
};

/**
 * 单列字符串映射器，用于按名称查名字
 */
class OrderStringMapper : public Mapper<std::string>
{
public:
    std::string mapper(ResultSet* resultSet) const override
    {
        return resultSet->getString(1);
    }
};


#endif // !_ORDERMAPPER_H_