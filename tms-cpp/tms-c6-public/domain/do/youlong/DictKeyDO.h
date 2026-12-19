#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/27 23:30:00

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
#ifndef _DICT_KEY_DO_
#define _DICT_KEY_DO_
#include "../DoInclude.h"

/**
 * DictKeyDO - data object mapping table t_dict_key.
 *
 * t_dict_key columns:
 *   dict_key_id   bigint       PK
 *   key_code      varchar(50)  dictionary key code
 *   key_name      varchar(50)  dictionary key display name
 *   remark        varchar(500) nullable remark
 *   deleted_flag  tinyint      soft delete flag (0 = normal)
 *   update_time   datetime
 *   create_time   datetime
 */
class DictKeyDO : public BaseDO
{
    MYSQL_SYNTHESIZE(string, dictKeyId, DictKeyId)
    MYSQL_SYNTHESIZE(string, keyCode, KeyCode)
    MYSQL_SYNTHESIZE(string, keyName, KeyName)
    MYSQL_SYNTHESIZE(string, remark, Remark)
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag)
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime)
    MYSQL_SYNTHESIZE(string, createTime, CreateTime)
public:
    DictKeyDO() : BaseDO("t_dict_key")
    {
        MYSQL_ADD_FIELD_PK("dict_key_id", "s", dictKeyId);
        MYSQL_ADD_FIELD("key_code", "s", keyCode);
        MYSQL_ADD_FIELD("key_name", "s", keyName);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;
#endif // !_DICT_KEY_DO_