#pragma once
#ifndef _CABINETDO_H_
#define _CABINETDO_H_

#include "../DoInclude.h"

// 柜型数据对象，对应表 t_material_cabinet
class CabinetDO : public BaseDO
{
    // 柜型ID
    MYSQL_SYNTHESIZE(int64_t, cabinetId, CabinetId);
    // 柜型名称，如 20GP / 40HQ
    MYSQL_SYNTHESIZE(string, cabinetName, CabinetName);
    // 企业id，为空表示平台级公共字典
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // 柜型皮重，数据库为 decimal(10,2)
    MYSQL_SYNTHESIZE(double, tare, Tare);
    // 默认状态：1 默认
    MYSQL_SYNTHESIZE(int, defaultFlag, DefaultFlag);
    // 禁用状态：1 禁用
    MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
    // 删除状态：1 删除
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // 创建人ID
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // 创建人名称，数据库允许为空
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 更新时间
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
    CabinetDO() : BaseDO("t_material_cabinet")
    {
        MYSQL_ADD_FIELD_PK("cabinet_id", "ll", cabinetId);
        MYSQL_ADD_FIELD("cabinet_name", "s", cabinetName);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, true);
        MYSQL_ADD_FIELD("tare", "d", tare);
        MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
        MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, true);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<CabinetDO> PtrCabinetDO;

#endif // !_CABINETDO_H_