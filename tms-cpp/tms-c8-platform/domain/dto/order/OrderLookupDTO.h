#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
#ifndef _ORDER_LOOKUP_DTO_H_
#define _ORDER_LOOKUP_DTO_H_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One business type option of the order form.
 * Source table: t_material_business_type.
 */
class BusinessTypeOptionDTO : public oatpp::DTO
{
	DTO_INIT(BusinessTypeOptionDTO, DTO);

	// Business type ID, filled into t_order.container_business_type_id
	API_DTO_FIELD_REQUIRE(UInt64, businessTypeId, ZH_WORDS_GETTER("order.list-field.businessTypeId"), true);
	// Business type name shown in the option list
	API_DTO_FIELD_REQUIRE(String, businessTypeName, ZH_WORDS_GETTER("order.list-field.businessTypeName"), true);
};

/**
 * One cabinet type option of the order form.
 * Source table: t_material_cabinet.
 */
class CabinetTypeOptionDTO : public oatpp::DTO
{
	DTO_INIT(CabinetTypeOptionDTO, DTO);

	// Cabinet type ID
	API_DTO_FIELD_REQUIRE(UInt64, cabinetId, ZH_WORDS_GETTER("order.list-field.cabinetId"), true);
	// Cabinet type name, for example 20GP or 40HQ
	API_DTO_FIELD_REQUIRE(String, cabinetName, ZH_WORDS_GETTER("order.list-field.cabinetName"), true);
};

/**
 * One goods option of the order form.
 * Source table: t_material_goods.
 */
class GoodsOptionDTO : public oatpp::DTO
{
	DTO_INIT(GoodsOptionDTO, DTO);

	// Goods ID
	API_DTO_FIELD_REQUIRE(UInt64, goodsId, ZH_WORDS_GETTER("order.list-field.goodsId"), true);
	// Goods name, filled into the order form
	API_DTO_FIELD_REQUIRE(String, goodsName, ZH_WORDS_GETTER("order.list-field.goodsName"), true);
	// Goods type text, filled back into the order form together with the name
	API_DTO_FIELD_REQUIRE(String, goodsType, ZH_WORDS_GETTER("order.list-field.goodsType"), true);
};

/**
 * One order card of the order list.
 * Source table: t_order, joined with the shipper and the dispatcher employee.
 */
class OrderSummaryDTO : public oatpp::DTO
{
	DTO_INIT(OrderSummaryDTO, DTO);

	// Order ID
	API_DTO_FIELD_REQUIRE(UInt64, orderId, ZH_WORDS_GETTER("order.list-field.orderId"), true);
	// Order number
	API_DTO_FIELD_REQUIRE(String, orderNo, ZH_WORDS_GETTER("order.list-field.orderNo"), true);
	// Shipper short name
	API_DTO_FIELD_REQUIRE(String, shipperShortName, ZH_WORDS_GETTER("order.list-field.shipperShortName"), true);
	// Dispatcher name
	API_DTO_FIELD_REQUIRE(String, dispatcherName, ZH_WORDS_GETTER("order.list-field.dispatcherName"), true);
	// Order status code
	API_DTO_FIELD_REQUIRE(Int32, status, ZH_WORDS_GETTER("order.list-field.status"), true);
	// Order status name displayed on the order card
	API_DTO_FIELD_REQUIRE(String, statusName, ZH_WORDS_GETTER("order.list-field.statusName"), true);
	// Loading time, omitted when the order has no loading plan yet
	API_DTO_FIELD_REQUIRE(String, loadTime, ZH_WORDS_GETTER("order.list-field.loadTime"), false);
	// Unloading time, omitted when the order has no unloading plan yet
	API_DTO_FIELD_REQUIRE(String, unloadTime, ZH_WORDS_GETTER("order.list-field.unloadTime"), false);
};

/**
 * Paged goods options.
 */
class GoodsPageDTO : public PageDTO<GoodsOptionDTO::Wrapper>
{
	DTO_INIT(GoodsPageDTO, PageDTO<GoodsOptionDTO::Wrapper>);
};

/**
 * Paged order cards.
 */
class OrderPageDTO : public PageDTO<OrderSummaryDTO::Wrapper>
{
	DTO_INIT(OrderPageDTO, PageDTO<OrderSummaryDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ORDER_LOOKUP_DTO_H_
