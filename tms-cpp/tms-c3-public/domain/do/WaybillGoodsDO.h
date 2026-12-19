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
#ifndef _WAYBILL_GOODS_DO_
#define _WAYBILL_GOODS_DO_

#include <cstdint>
#include "DoInclude.h"

/**
 * Waybill goods database entity, mapped from table t_waybill_goods.
 */
class WaybillGoodsDO : public BaseDO
{
	// Primary key (bigint)
	MYSQL_SYNTHESIZE(uint64_t, waybillGoodsId, WaybillGoodsId);
	// Waybill id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
	// Order id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, orderId, OrderId);
	// Order goods item id (bigint)
	MYSQL_SYNTHESIZE(uint64_t, orderGoodsId, OrderGoodsId);
	// Goods type (varchar 200)
	MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
	// Goods name (varchar 200)
	MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
	// Goods quantity (decimal 20,3)
	MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
	// Goods unit (tinyint)
	MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
	// Remark (varchar 1000)
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Create time (datetime)
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time (datetime)
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	WaybillGoodsDO() : BaseDO("t_waybill_goods")
	{
		MYSQL_ADD_FIELD_PK("waybill_goods_id", "ull", waybillGoodsId);
		MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ull", waybillId, false);
		MYSQL_ADD_FIELD_NULLABLE("order_id", "ull", orderId, false);
		MYSQL_ADD_FIELD_NULLABLE("order_goods_id", "ull", orderGoodsId, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_type", "s", goodsType, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_name", "s", goodsName, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_quantity", "d", goodsQuantity, false);
		MYSQL_ADD_FIELD_NULLABLE("goods_unit", "i", goodsUnit, false);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
	}
};

// Smart pointer alias of the waybill goods entity
typedef std::shared_ptr<WaybillGoodsDO> PtrWaybillGoodsDO;

#endif // !_WAYBILL_GOODS_DO_
