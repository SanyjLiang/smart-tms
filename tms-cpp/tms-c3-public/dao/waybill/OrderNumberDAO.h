#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/29 14:30:00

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
#ifndef _ORDER_NUMBER_DAO_
#define _ORDER_NUMBER_DAO_

#include <cstdint>
#include "BaseDAO.h"
#include "../../domain/do/OrderDO.h"

/**
 * Data access object used to resolve the order number of a waybill.
 * The order columns of t_waybill are bigint without a foreign key, so the
 * order number is read from t_order when it is needed by a view object.
 */
class OrderNumberDAO : public BaseDAO
{
public:
	// Query the order number by primary key, returns null when not found
	PtrOrderDO selectNoById(int64_t orderId);
};

#endif // !_ORDER_NUMBER_DAO_