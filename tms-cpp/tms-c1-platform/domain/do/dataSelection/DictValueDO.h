#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/24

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
#ifndef _DICTVALUE_DO_H_
#define _DICTVALUE_DO_H_

#include "../DoInclude.h"
#include <cstdint>

// Maps every column of t_dict_value; unset pointers represent unassigned values.
class DictValueDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, dictValueId, DictValueId);
    MYSQL_SYNTHESIZE(int64_t, dictKeyId, DictKeyId);
    MYSQL_SYNTHESIZE(std::string, valueCode, ValueCode);
    MYSQL_SYNTHESIZE(std::string, valueName, ValueName);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::int32_t, sort, Sort);
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DictValueDO() : BaseDO("t_dict_value")
    {
        MYSQL_ADD_FIELD_PK("dict_value_id", "ll", dictValueId);
        MYSQL_ADD_FIELD_NULLABLE("dict_key_id", "ll", dictKeyId, false);
        MYSQL_ADD_FIELD_NULLABLE("value_code", "s", valueCode, false);
        MYSQL_ADD_FIELD_NULLABLE("value_name", "s", valueName, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("sort", "i", sort, false);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<DictValueDO> PtrDictValueDO;

#endif // _DICTVALUE_DO_H_
