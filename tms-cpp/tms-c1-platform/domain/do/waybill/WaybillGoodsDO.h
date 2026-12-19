#pragma once
#ifndef _WAYBILLGOODSDO_H_
#define _WAYBILLGOODSDO_H_
#include <string>
#include <cstdint>
#include "../DoInclude.h"

/**
 * 数据库实体类：运单-货物
 */
class WaybillGoodsDO : public BaseDO
{
	// 主键
	MYSQL_SYNTHESIZE(int64_t, waybillGoodsId, WaybillGoodsId);
	// 运单id
	MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
	// 订单id
	MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
	// 运单货物项目id
	MYSQL_SYNTHESIZE(int64_t, orderGoodsId, OrderGoodsId);
	// 货物类型
	MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
	// 货物名称
	MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
	// 货物量
	MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
	// 货物单位
	MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
	// 备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
	// 构造函数，绑定表名 "t_waybill_goods"
	WaybillGoodsDO() : BaseDO("t_waybill_goods")
	{
		// 主键绑定
		MYSQL_ADD_FIELD_PK("waybill_goods_id", "ll", waybillGoodsId);

		// 普通字段绑定
		MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
		MYSQL_ADD_FIELD("order_id", "ll", orderId);
		MYSQL_ADD_FIELD("order_goods_id", "ll", orderGoodsId);
		MYSQL_ADD_FIELD("goods_type", "s", goodsType);
		MYSQL_ADD_FIELD("goods_name", "s", goodsName);
		MYSQL_ADD_FIELD("goods_quantity", "d", goodsQuantity);
		MYSQL_ADD_FIELD("goods_unit", "i", goodsUnit);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

// 给WaybillGoodsDO智能指针设定一个别名方便使用
typedef std::shared_ptr<WaybillGoodsDO> PtrWaybillGoodsDO;

#endif // !_WAYBILLGOODSDO_H_