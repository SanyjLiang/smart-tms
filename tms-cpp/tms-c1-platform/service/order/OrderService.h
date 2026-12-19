#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: white1
 @Date: 2026/11/28 19:20:00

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
#ifndef _ORDERSERVICE_H_
#define _ORDERSERVICE_H_

#include <cstdint>
#include <string>

#include "domain/vo/order/OrderVO.h"
#include "domain/query/order/OrderQuery.h"
#include "domain/dto/order/OrderDTO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/order/OrderAssignDriverDTO.h"
#include "domain/dto/order/OrderModifyDTO.h"

class OrderService {
public:
    // 修改订单
    bool modifyOrder(const OrderModifyDTO::Wrapper& dto, const PayloadDTO& payload, std::string& orderNo);
    // 分配司机
    bool assignDriver(const OrderAssignDriverDTO::Wrapper& dto, const PayloadDTO& payload, OrderAssignDriverVO::Wrapper& result);
    OrderPageDTO::Wrapper listAll(const OrderQuery::Wrapper& query);
    OrderDetailDTO::Wrapper getById(int64_t orderId, const PayloadDTO& payload);
    OrderIdentityDTO::Wrapper saveData(const OrderAddDTO::Wrapper& dto);
};

#endif // !_ORDERSERVICE_H_
