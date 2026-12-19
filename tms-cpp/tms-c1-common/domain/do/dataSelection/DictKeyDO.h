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
#ifndef _DICTKEY_DO_H_
#define _DICTKEY_DO_H_

#include "../DoInclude.h"
#include <cstdint>

// Maps every column of t_dict_key; unset pointers represent unassigned values.
class DictKeyDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, dictKeyId, DictKeyId);
    MYSQL_SYNTHESIZE(std::string, keyCode, KeyCode);
    MYSQL_SYNTHESIZE(std::string, keyName, KeyName);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DictKeyDO() : BaseDO("t_dict_key")
    {
        MYSQL_ADD_FIELD_PK("dict_key_id", "ll", dictKeyId);
        MYSQL_ADD_FIELD_NULLABLE("key_code", "s", keyCode, false);
        MYSQL_ADD_FIELD_NULLABLE("key_name", "s", keyName, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;

#endif // _DICTKEY_DO_H_
