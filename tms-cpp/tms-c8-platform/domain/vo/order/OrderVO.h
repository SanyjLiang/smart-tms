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

#include "domain/dto/order/OrderDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class OrderCostVO : public oatpp::DTO
{
    DTO_INIT(OrderCostVO, oatpp::DTO);

    API_DTO_FIELD_DEFAULT(UInt64, orderCostId, ZH_WORDS_GETTER("order.field.orderCostId"));
    API_DTO_FIELD_DEFAULT(UInt64, costItemId, ZH_WORDS_GETTER("order.field.costItemId"));
    API_DTO_FIELD_DEFAULT(Int32, costItemType, ZH_WORDS_GETTER("order.field.costItemType"));
    API_DTO_FIELD_DEFAULT(Int32, category, ZH_WORDS_GETTER("order.field.costCategory"));
    API_DTO_FIELD_DEFAULT(String, costItemName, ZH_WORDS_GETTER("order.field.costItemName"));
    API_DTO_FIELD_DEFAULT(Float64, costAmount, ZH_WORDS_GETTER("order.field.costAmount"));
};

class OrderAssignmentVO : public oatpp::DTO
{
    DTO_INIT(OrderAssignmentVO, oatpp::DTO);

    API_DTO_FIELD_DEFAULT(UInt64, waybillId, ZH_WORDS_GETTER("order.field.waybillId"));
    API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("order.field.waybillNumber"));
    API_DTO_FIELD_DEFAULT(UInt64, driverId, ZH_WORDS_GETTER("order.field.driverId"));
    API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("order.field.driverName"));
    API_DTO_FIELD_DEFAULT(UInt64, vehicleId, ZH_WORDS_GETTER("order.field.vehicleId"));
    API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("order.field.vehicleNumber"));
};

class OrderIdentityVO : public oatpp::DTO
{
    DTO_INIT(OrderIdentityVO, oatpp::DTO);

    API_DTO_FIELD_DEFAULT(UInt64, orderId, ZH_WORDS_GETTER("order.field.orderId"));
    API_DTO_FIELD_DEFAULT(String, orderNo, ZH_WORDS_GETTER("order.field.orderNo"));
};

class OrderAssignDriverVO : public OrderAssignmentVO
{
    DTO_INIT(OrderAssignDriverVO, OrderAssignmentVO);

    API_DTO_FIELD_DEFAULT(UInt64, orderId, ZH_WORDS_GETTER("order.field.orderId"));
    API_DTO_FIELD_DEFAULT(Int32, scheduleFlag, ZH_WORDS_GETTER("order.field.scheduleFlag"));
};

class OrderDetailVO : public OrderAddDTO
{
    DTO_INIT(OrderDetailVO, OrderAddDTO);

    API_DTO_FIELD_DEFAULT(UInt64, orderId, ZH_WORDS_GETTER("order.field.orderId"));
    API_DTO_FIELD_DEFAULT(String, orderNo, ZH_WORDS_GETTER("order.field.orderNo"));
    API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("order.field.status"));
    API_DTO_FIELD_DEFAULT(String, statusName, ZH_WORDS_GETTER("order.field.statusName"));
    API_DTO_FIELD_DEFAULT(Int32, orderType, ZH_WORDS_GETTER("order.field.orderType"));
    API_DTO_FIELD_DEFAULT(String, orderTypeName, ZH_WORDS_GETTER("order.field.orderTypeName"));
    API_DTO_FIELD_DEFAULT(Int32, scheduleFlag, ZH_WORDS_GETTER("order.field.scheduleFlag"));
    API_DTO_FIELD_DEFAULT(String, companyName, ZH_WORDS_GETTER("order.field.companyName"));
    API_DTO_FIELD_DEFAULT(String, shipperName, ZH_WORDS_GETTER("order.field.shipperName"));
    API_DTO_FIELD_DEFAULT(String, scheduleName, ZH_WORDS_GETTER("order.field.scheduleName"));
    API_DTO_FIELD_DEFAULT(String, creatorName, ZH_WORDS_GETTER("order.field.creatorName"));
    API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("order.field.createTime"));
    API_DTO_FIELD_DEFAULT(String, updateTime, ZH_WORDS_GETTER("order.field.updateTime"));
    API_DTO_FIELD_DEFAULT(List<OrderCostVO::Wrapper>, costs, ZH_WORDS_GETTER("order.field.costs"));
    API_DTO_FIELD_DEFAULT(List<OrderAssignmentVO::Wrapper>, assignments, ZH_WORDS_GETTER("order.field.assignments"));
};

class OrderDetailJsonVO : public JsonVO<OrderDetailVO::Wrapper>
{
    DTO_INIT(OrderDetailJsonVO, JsonVO<OrderDetailVO::Wrapper>);
};

class OrderIdentityJsonVO : public JsonVO<OrderIdentityVO::Wrapper>
{
    DTO_INIT(OrderIdentityJsonVO, JsonVO<OrderIdentityVO::Wrapper>);
};

class OrderAssignDriverJsonVO : public JsonVO<OrderAssignDriverVO::Wrapper>
{
    DTO_INIT(OrderAssignDriverJsonVO, JsonVO<OrderAssignDriverVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
