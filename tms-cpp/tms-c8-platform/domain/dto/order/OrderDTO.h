#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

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

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class OrderGoodsDTO : public oatpp::DTO
{
    DTO_INIT(OrderGoodsDTO, oatpp::DTO);

    API_DTO_FIELD_DEFAULT(UInt64, orderGoodsId, ZH_WORDS_GETTER("order.field.orderGoodsId"));
    API_DTO_FIELD_REQUIRE(String, goodsName, ZH_WORDS_GETTER("order.field.goodsName"), true);
    API_DTO_FIELD_REQUIRE(String, goodsType, ZH_WORDS_GETTER("order.field.goodsType"), true);
    API_DTO_FIELD_REQUIRE(Int32, goodsUnit, ZH_WORDS_GETTER("order.field.goodsUnit"), true);
    API_DTO_FIELD_REQUIRE(Float64, goodsQuantity, ZH_WORDS_GETTER("order.field.goodsQuantity"), true);
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("order.field.goodsRemark"));
    API_DTO_FIELD_DEFAULT(Float64, goodsRemainQuantity, ZH_WORDS_GETTER("order.field.goodsRemainQuantity"));
};

class OrderPathDTO : public oatpp::DTO
{
    DTO_INIT(OrderPathDTO, oatpp::DTO);

    API_DTO_FIELD_REQUIRE(Int32, type, ZH_WORDS_GETTER("order.field.pathType"), true);
    API_DTO_FIELD_REQUIRE(String, province, ZH_WORDS_GETTER("order.field.province"), true);
    API_DTO_FIELD_DEFAULT(String, provinceName, ZH_WORDS_GETTER("order.field.provinceName"));
    API_DTO_FIELD_REQUIRE(String, city, ZH_WORDS_GETTER("order.field.city"), true);
    API_DTO_FIELD_DEFAULT(String, cityName, ZH_WORDS_GETTER("order.field.cityName"));
    API_DTO_FIELD_DEFAULT(String, district, ZH_WORDS_GETTER("order.field.district"));
    API_DTO_FIELD_DEFAULT(String, districtName, ZH_WORDS_GETTER("order.field.districtName"));
    API_DTO_FIELD_REQUIRE(String, address, ZH_WORDS_GETTER("order.field.address"), true);
    API_DTO_FIELD_DEFAULT(String, contactName, ZH_WORDS_GETTER("order.field.contactName"));
    API_DTO_FIELD_DEFAULT(String, contactPhone, ZH_WORDS_GETTER("order.field.contactPhone"));
};

class OrderAddDTO : public oatpp::DTO
{
    DTO_INIT(OrderAddDTO, oatpp::DTO);

    API_DTO_FIELD_REQUIRE(UInt64, shipperId, ZH_WORDS_GETTER("order.field.shipperId"), true);
    API_DTO_FIELD_REQUIRE(UInt64, scheduleId, ZH_WORDS_GETTER("order.field.scheduleId"), true);
    API_DTO_FIELD_REQUIRE(Int32, businessTypeCode, ZH_WORDS_GETTER("order.field.businessTypeCode"), true);
    API_DTO_FIELD_DEFAULT(UInt64, containerBusinessTypeId, ZH_WORDS_GETTER("order.field.containerBusinessTypeId"));
    API_DTO_FIELD_DEFAULT(UInt64, cabinetId, ZH_WORDS_GETTER("order.field.cabinetId"));
    API_DTO_FIELD_DEFAULT(String, areaId, ZH_WORDS_GETTER("order.field.areaId"));
    API_DTO_FIELD_DEFAULT(Int64, distance, ZH_WORDS_GETTER("order.field.distance"));
    API_DTO_FIELD_DEFAULT(String, loadTime, ZH_WORDS_GETTER("order.field.loadTime"));
    API_DTO_FIELD_DEFAULT(String, unloadTime, ZH_WORDS_GETTER("order.field.unloadTime"));
    API_DTO_FIELD_DEFAULT(String, latestPackingTime, ZH_WORDS_GETTER("order.field.latestPackingTime"));
    API_DTO_FIELD_DEFAULT(String, shipperContact, ZH_WORDS_GETTER("order.field.shipperContact"));
    API_DTO_FIELD_DEFAULT(String, shipperOrderNumber, ZH_WORDS_GETTER("order.field.shipperOrderNumber"));
    API_DTO_FIELD_DEFAULT(Int32, taxPoint, ZH_WORDS_GETTER("order.field.taxPoint"));
    API_DTO_FIELD_DEFAULT(Float64, singleTripReceiveAmount, ZH_WORDS_GETTER("order.field.singleTripReceiveAmount"));
    API_DTO_FIELD_DEFAULT(Float64, singleTripFreightAmount, ZH_WORDS_GETTER("order.field.singleTripFreightAmount"));
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("order.field.remark"));
    API_DTO_FIELD_REQUIRE(List<OrderGoodsDTO::Wrapper>, goods, ZH_WORDS_GETTER("order.field.goods"), true);
    API_DTO_FIELD_REQUIRE(List<OrderPathDTO::Wrapper>, paths, ZH_WORDS_GETTER("order.field.paths"), true);
};

class OrderModifyDTO : public OrderAddDTO
{
    DTO_INIT(OrderModifyDTO, OrderAddDTO);

    API_DTO_FIELD_REQUIRE(UInt64, orderId, ZH_WORDS_GETTER("order.field.orderId"), true);
    API_DTO_FIELD_REQUIRE(String, updateTime, ZH_WORDS_GETTER("order.field.previousUpdateTime"), true);
};

class OrderAssignDriverDTO : public oatpp::DTO
{
    DTO_INIT(OrderAssignDriverDTO, oatpp::DTO);

    API_DTO_FIELD_REQUIRE(UInt64, orderId, ZH_WORDS_GETTER("order.field.orderId"), true);
    API_DTO_FIELD_REQUIRE(UInt64, driverId, ZH_WORDS_GETTER("order.field.driverId"), true);
    API_DTO_FIELD_REQUIRE(UInt64, vehicleId, ZH_WORDS_GETTER("order.field.vehicleId"), true);
};

#include OATPP_CODEGEN_END(DTO)
