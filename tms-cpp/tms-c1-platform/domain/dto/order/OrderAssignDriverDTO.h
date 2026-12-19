#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c1-platform order group
 @Date: 2026/11/21 19:55:00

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

#ifndef _ORDERASSIGNDRIVERDTO_H_
#define _ORDERASSIGNDRIVERDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 分配司机的请求体DTO。
 * 字段名与订单表字段保持一致，便于直接映射到DO。
 * TODO: 合并到c1之前，对照业务流程图和订单表确认司机字段名
 * （如订单表是否区分主驾/副驾，是否需要同时记录分配时间）。
 */
class OrderAssignDriverDTO : public oatpp::DTO
{
	DTO_INIT(OrderAssignDriverDTO, DTO);

	// 订单编号，必填，用于定位要分配司机的订单
	API_DTO_FIELD_REQUIRE(Int64, orderId, ZH_WORDS_GETTER("order.field.orderId"), true);
	// 司机编号，必填，即本次分配的司机
	API_DTO_FIELD_REQUIRE(Int64, driverId, ZH_WORDS_GETTER("order.field.driverId"), true);
	// Vehicle id, required, the vehicle assigned together with the driver
	API_DTO_FIELD_REQUIRE(Int64, vehicleId, ZH_WORDS_GETTER("order.field.vehicleId"), true);
public :
	//数据校验
	std::string validate() {
		if (!orderId || orderId.getValue(0) <= 0)
			return "orderId invalidate.";
		if (!driverId || driverId.getValue(0) <= 0)
			return "driverId invalidate.";
		if (!vehicleId || vehicleId.getValue(0) <= 0)
			return "vehicleId invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_ORDERASSIGNDRIVERDTO_H_
