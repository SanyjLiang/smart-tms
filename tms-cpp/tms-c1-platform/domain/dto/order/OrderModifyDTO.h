#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Misira
 @Date: 2026/12/12 14:30:00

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
#ifndef _ORDERMODIFYDTO_H_
#define _ORDERMODIFYDTO_H_

#include "../../GlobalInclude.h"
#include "OrderDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the modify order endpoint.
 *
 * The format follows the c8 platform module: the whole order body plus the
 * order id and the update time of the version that was read. The update time
 * is used as an optimistic lock, so a concurrent modification is rejected
 * instead of being overwritten.
 */
class OrderModifyDTO : public OrderAddDTO
{
	DTO_INIT(OrderModifyDTO, OrderAddDTO);

	// Order id, required, identifies the order to modify
	API_DTO_FIELD_REQUIRE(Int64, orderId, ZH_WORDS_GETTER("order.field.orderId"), true);
	// The update time of the version that was read, used as an optimistic lock
	API_DTO_FIELD_REQUIRE(String, updateTime, ZH_WORDS_GETTER("order.field.previousUpdateTime"), true);

public:
	// Data validation: returns an empty string when the request is valid
	std::string validate() {
		const std::string base = OrderAddDTO::validate();
		if (!base.empty())
			return base;
		if (!orderId || orderId.getValue(0) <= 0)
			return "orderId invalidate.";
		if (!updateTime || updateTime->empty())
			return "updateTime invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ORDERMODIFYDTO_H_
