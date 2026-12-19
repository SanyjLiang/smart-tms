#pragma once
#ifndef _BUSSINESSTYPEDO_H_
#define _BUSSINESSTYPEDO_H_

#include "../DoInclude.h"

// 业务类型数据对象，对应表 t_material_business_type
class BussinessTypeDO : public BaseDO
{
    // 业务类型ID
    MYSQL_SYNTHESIZE(int64_t, businessTypeId, BusinessTypeId);
    // 业务类型名称
    MYSQL_SYNTHESIZE(string, businessTypeName, BusinessTypeName);
    // 业务代码
    MYSQL_SYNTHESIZE(string, businessTypeCode, BusinessTypeCode);
    // 企业id，为空表示平台级公共字典
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // 运输类型：1 去程 2 回程 3 短驳
    MYSQL_SYNTHESIZE(int, tripType, TripType);
    // 默认状态：1 默认
    MYSQL_SYNTHESIZE(int, defaultFlag, DefaultFlag);
    // 禁用状态：1 禁用
    MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
    // 删除状态：1 删除
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // 创建人ID
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // 创建人名称
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // 创建时间，格式 YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 更新时间，格式 YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
    BussinessTypeDO() : BaseDO("t_material_business_type")
    {
        MYSQL_ADD_FIELD_PK("business_type_id", "ll", businessTypeId);
        MYSQL_ADD_FIELD("business_type_name", "s", businessTypeName);
        MYSQL_ADD_FIELD("business_type_code", "s", businessTypeCode);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, true);
        MYSQL_ADD_FIELD("trip_type", "i", tripType);
        MYSQL_ADD_FIELD("default_flag", "i", defaultFlag);
        MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<BussinessTypeDO> PtrBussinessTypeDO;

#endif // !_BUSSINESSTYPEDO_H_