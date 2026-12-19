#pragma once

#ifndef _DICT_VALUE_DO_
#define _DICT_VALUE_DO_
#include "../DoInclude.h"
#include <cstdint>

//DO 是数据库里 “一行数据” 在 C++ 里的对象形式
//DO 就是把表格的一行搬进一个对象，之后 Service 里就能用 data.getValueName() 取值

/**
 * Dictionary value data entity, mapped from t_dict_value.
 */
class DictValueDO : public BaseDO
{
    // dictionary value id, primary key
    MYSQL_SYNTHESIZE(int64_t, dictValueId, DictValueId);//相当于声明int64_t dictValueId;同时自动生成 getDictValueId() 和 setDictValueId()。
    //MYSQL_SYNTHESIZE(type, var, Fun)展开后是：一个 std::shared_ptr<type> 成员 + getFun() / setFun() / getFunPtr() 三个方法
    // dictionary key id
    MYSQL_SYNTHESIZE(int64_t, dictKeyId, DictKeyId);
    // dictionary value code
    MYSQL_SYNTHESIZE(string, valueCode, ValueCode);
    // dictionary value name
    MYSQL_SYNTHESIZE(string, valueName, ValueName);
    // remark, nullable
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // sort order
    MYSQL_SYNTHESIZE(int, sort, Sort);
    // deleted flag: 0 normal, 1 deleted
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    DictValueDO() : BaseDO("t_dict_value")//告诉父类表名,意思是：这个 DO 对应 t_dict_value 表
    {
        MYSQL_ADD_FIELD_PK("dict_value_id", "ll", dictValueId);//给字段贴"数据库标签",这个成员 dictValueId，对应数据库列 dict_value_id，类型是 64 位整数。
        MYSQL_ADD_FIELD("dict_key_id", "ll", dictKeyId);
        MYSQL_ADD_FIELD("value_code", "s", valueCode);
        MYSQL_ADD_FIELD("value_name", "s", valueName);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DictValueDO> PtrDictValueDO;

#endif // !_DICT_VALUE_DO_

