#pragma once
#ifndef _LMZ_WAYBILL_GOODS_DO_WAYBILL_GOODS_DO_
#define _LMZ_WAYBILL_GOODS_DO_WAYBILL_GOODS_DO_
#include "../DoInclude.h"

class WayBillGoodsDO : public BaseDO {
    MYSQL_SYNTHESIZE(int64_t, waybillGoodsId, WaybillGoodsId);
    MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(int64_t, orderId, OrderId);
    MYSQL_SYNTHESIZE(int64_t, orderGoodsId, OrderGoodsId);
    MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
    MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
    MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
    MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
    MYSQL_SYNTHESIZE(string, remark, Remark);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    t_waybill_goodsDO() : BaseDO("t_waybill_goods")
    {
        MYSQL_ADD_FIELD("waybill_goods_id", "ll", waybillGoodsId);
        MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
        MYSQL_ADD_FIELD("order_id", "ll", orderId);
        MYSQL_ADD_FIELD("order_goods_id", "ll", orderGoodsId);
        MYSQL_ADD_FIELD("goods_type", "s", goodsType);
        MYSQL_ADD_FIELD("goods_name", "s", goodsName);
        MYSQL_ADD_FIELD("goods_quantity", "d", goodsQuantity);
        MYSQL_ADD_FIELD("goods_unit", "i", goodsUnit);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

typedef std::shared_ptr<WayBillGoodsDO> PtrWayBillGoodsDO;
#endif // !_LMZ_WAYBILL_GOODS_DO_WAYBILL_GOODS_DO_
