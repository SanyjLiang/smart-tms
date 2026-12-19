#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/24 19:50:00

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
#ifndef _ORDER_GOODS_DO_
#define _ORDER_GOODS_DO_

#include <cstdint>
#include "DoInclude.h"

/**
 * Order goods database entity, mapped from table t_order_goods.
 */
class OrderGoodsDO : public BaseDO
{
	// Primary key (bigint)
	MYSQL_SYNTHESIZE(uint64_t, orderGoodsId, OrderGoodsId);
	// Order id (varchar 100)
	MYSQL_SYNTHESIZE(string, orderId, OrderId);
	// Goods name (varchar 100)
	MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
	// Goods type category (varchar 100)
	MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
	// Goods quantity (decimal 11,3)
	MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
	// Goods unit (tinyint)
	MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
	// Remark (varchar 1000)
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Update time (datetime)
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time (datetime)
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	OrderGoodsDO() : BaseDO("t_order_goods")
	{
		MYSQL_ADD_FIELD_PK("order_goods_id", "ull", orderGoodsId);
		MYSQL_ADD_FIELD_NULLABLE("order_id", "s", orderId, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_name", "s", goodsName, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_type", "s", goodsType, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_quantity", "d", goodsQuantity, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_unit", "i", goodsUnit, false);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

// Smart pointer alias of the order goods entity
typedef std::shared_ptr<OrderGoodsDO> PtrOrderGoodsDO;

#endif // !_ORDER_GOODS_DO_
