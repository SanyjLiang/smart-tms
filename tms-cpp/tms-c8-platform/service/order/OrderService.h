#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: rei
 @Date: 2026/11/24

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

#include "domain/query/order/OrderDetailQuery.h"
#include "domain/vo/order/OrderVO.h"

class OrderService
{
public:
    OrderDetailVO::Wrapper queryOrderDetail(const OrderDetailQuery::Wrapper& query,
        const PayloadDTO& payload);
    OrderIdentityVO::Wrapper addOrder(const OrderAddDTO::Wrapper& dto, const PayloadDTO& payload);
    OrderIdentityVO::Wrapper modifyOrder(const OrderModifyDTO::Wrapper& dto,
        const PayloadDTO& payload);
    OrderAssignDriverVO::Wrapper assignDriver(const OrderAssignDriverDTO::Wrapper& dto,
        const PayloadDTO& payload);
};
