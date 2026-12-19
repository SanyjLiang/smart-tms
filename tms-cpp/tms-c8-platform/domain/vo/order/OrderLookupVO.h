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
#ifndef _ORDER_LOOKUP_VO_H_
#define _ORDER_LOOKUP_VO_H_

#include "../../GlobalInclude.h"
#include "../../dto/order/OrderLookupDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response of the business type lookup, data is a list of options.
 */
class BusinessTypesJsonVO : public JsonVO<oatpp::List<BusinessTypeOptionDTO::Wrapper>>
{
	DTO_INIT(BusinessTypesJsonVO, JsonVO<oatpp::List<BusinessTypeOptionDTO::Wrapper>>);
};

/**
 * Response of the cabinet type lookup, data is a list of options.
 */
class CabinetTypesJsonVO : public JsonVO<oatpp::List<CabinetTypeOptionDTO::Wrapper>>
{
	DTO_INIT(CabinetTypesJsonVO, JsonVO<oatpp::List<CabinetTypeOptionDTO::Wrapper>>);
};

/**
 * Response of the goods name lookup, data is a page of options.
 */
class GoodsPageJsonVO : public JsonVO<GoodsPageDTO::Wrapper>
{
	DTO_INIT(GoodsPageJsonVO, JsonVO<GoodsPageDTO::Wrapper>);
};

/**
 * Response of the order list lookup, data is a page of order cards.
 */
class OrdersPageJsonVO : public JsonVO<OrderPageDTO::Wrapper>
{
	DTO_INIT(OrdersPageJsonVO, JsonVO<OrderPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ORDER_LOOKUP_VO_H_
