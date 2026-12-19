#ifndef _ORDER_GOODS_DO_
#define _ORDER_GOODS_DO_
#include "../DoInclude.h"

/**
 * 订单货物明细 数据对象（t_order_goods）
 */
class OrderGoodsDO : public BaseDO
{
    // 主键ID
    MYSQL_SYNTHESIZE(int64_t, orderGoodsId, OrderGoodsId);
    // 订单ID varchar(100)
    MYSQL_SYNTHESIZE(string, orderId, OrderId);
    // 货物名称
    MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
    // 货物类型分类
    MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
    // 货物量 decimal(11,3)
    MYSQL_SYNTHESIZE(double, goodsQuantity, GoodsQuantity);
    // 获取单位 tinyint
    MYSQL_SYNTHESIZE(int, goodsUnit, GoodsUnit);
    // 备注（可空）
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // 更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    OrderGoodsDO() : BaseDO("t_order_goods")
    {
        MYSQL_ADD_FIELD_PK("order_goods_id", "ll", orderGoodsId);
        MYSQL_ADD_FIELD_NULLABLE("order_id", "s", orderId, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_name", "s", goodsName, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_type", "s", goodsType, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_quantity", "d", goodsQuantity, false);
        MYSQL_ADD_FIELD_NULLABLE("goods_unit", "i", goodsUnit, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<OrderGoodsDO> PtrOrderGoodsDO;
#endif