#pragma once
#ifndef _GOODSDO_H_
#define _GOODSDO_H_

#include "../DoInclude.h"

// 货物数据对象，对应表 t_material_goods
class GoodsDO : public BaseDO
{
    // 货物ID
    MYSQL_SYNTHESIZE(int64_t, goodsId, GoodsId);
    // 企业id，为空表示平台级公共字典
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // 货物名称
    MYSQL_SYNTHESIZE(string, goodsName, GoodsName);
    // 货物类型，字符串，非外键
    MYSQL_SYNTHESIZE(string, goodsType, GoodsType);
    // 排序
    MYSQL_SYNTHESIZE(int, sort, Sort);
    // 删除状态：1 删除；本表没有禁用字段
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // 创建人ID
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // 创建人名称
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
    GoodsDO() : BaseDO("t_material_goods")
    {
        MYSQL_ADD_FIELD_PK("goods_id", "ll", goodsId);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, true);
        MYSQL_ADD_FIELD("goods_name", "s", goodsName);
        MYSQL_ADD_FIELD("goods_type", "s", goodsType);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<GoodsDO> PtrGoodsDO;

#endif // !_GOODSDO_H_