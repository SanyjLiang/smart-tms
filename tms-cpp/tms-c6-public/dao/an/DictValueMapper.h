#pragma once

#ifndef _DICT_VALUE_MAPPER_
#define _DICT_VALUE_MAPPER_

#include "Mapper.h"
#include "domain/do/an/DictValueDO.h"
//Mapper 是 "数据库一行 → 一个 C++ 对象" 的翻译器。
//MySQL 给的本质上是ResultSet——一张二维表，你只能按 "第几行、第几列" 去取东西：
//esultSet 不知道第 3 列叫 value_code，也不知道第 1 列该用 int64_t 接。Mapper 就是干这个的：
//把 "第 1 列的值" 翻译成 data.setDictValueId(...)，把 "第 4 列的值" 翻译成 data.setValueName(...)。
//翻译完，Service 拿到的就是有名字、有类型、能干活的 DictValueDO，直接 row.getValueName() 就能用。
class DictValueMapper : public Mapper<DictValueDO>
{
public:
    DictValueDO mapper(ResultSet* resultSet) const override
    {
        DictValueDO data;
        data.setDictValueId(resultSet->getInt64(1));
        data.setDictKeyId(resultSet->getInt64(2));
        data.setValueCode(std::string(resultSet->getString(3)));
        data.setValueName(std::string(resultSet->getString(4)));
        data.setRemark(resultSet->isNull(5)
            ? std::string("")
            : std::string(resultSet->getString(5)));
        data.setSort(resultSet->getInt(6));
        data.setDeletedFlag(resultSet->getInt(7));
        data.setUpdateTime(std::string(resultSet->getString(8)));
        data.setCreateTime(std::string(resultSet->getString(9)));
        return data;
    }
};

#endif // !_DICT_VALUE_MAPPER_