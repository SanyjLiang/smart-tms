#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: R
 @Date: 2026/11/25 16:38:39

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
#ifndef _WAYBILL_GOODS_DO_H_
#define _WAYBILL_GOODS_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * WaybillGoods data object, mapped to table t_waybill_goods.
 */
class WaybillGoodsDO : public BaseDO
{
	// Primary key, Waybill goods id
	MYSQL_SYNTHESIZE(int64_t, waybillGoodsId, WaybillGoodsId);
	// Waybill id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// Order id
	MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
	// Order goods id
	MYSQL_SYNTHESIZE(int64_t, orderGoodsId, OrderGoodsId);
	// Goods type
	MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
	// Goods name
	MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
	// Goods quantity
	MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
	// Goods unit
	MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	WaybillGoodsDO() : BaseDO("t_waybill_goods")
	{
		MYSQL_ADD_FIELD_PK("waybill_goods_id", "ll", waybillGoodsId);
		MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD("order_id", "ll", orderId);
		MYSQL_ADD_FIELD("order_goods_id", "ll", orderGoodsId);
		MYSQL_ADD_FIELD("goods_type", "s", goodsType);
		MYSQL_ADD_FIELD("goods_name", "s", goodsName);
		MYSQL_ADD_FIELD("goods_quantity", "d", goodsQuantity);
		MYSQL_ADD_FIELD("goods_unit", "i", goodsUnit);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<WaybillGoodsDO> PtrWaybillGoodsDO;

#endif // !_WAYBILL_GOODS_DO_H_
