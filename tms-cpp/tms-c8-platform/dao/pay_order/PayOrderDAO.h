#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:16:22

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
#ifndef _PAY_ORDER_DAO_
#define _PAY_ORDER_DAO_
#include "BaseDAO.h"
#include "domain/do/pay_order/PayOrderDO.h"

/**
 * Data access of table t_pay_order.
 * Only the inherited insert / update methods are used.
 */
class PayOrderDAO : public BaseDAO
{
};
#endif // !_PAY_ORDER_DAO_
