#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/25 02:17:00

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

#include <cstdint>
#include "DoInclude.h"

/**
 * Data object of the t_dict_key table, the key part of the data dictionary.
 * One dictionary key owns several dictionary values, see DictValueDO.
 */
class DictKeyDO : public BaseDO
{
    // Dictionary key id, primary key
    MYSQL_SYNTHESIZE(uint64_t, dictKeyId, DictKeyId);
    // Dictionary code, used by the business code to locate the dictionary
    MYSQL_SYNTHESIZE(std::string, keyCode, KeyCode);
    // Dictionary name
    MYSQL_SYNTHESIZE(std::string, keyName, KeyName);
    // Remark, nullable in database
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Deleted flag, 0 not deleted, 1 deleted
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // Update time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    // Create time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DictKeyDO() : BaseDO("t_dict_key")
    {
        MYSQL_ADD_FIELD_PK("dict_key_id", "ull", dictKeyId);
        MYSQL_ADD_FIELD("key_code", "s", keyCode);
        MYSQL_ADD_FIELD("key_name", "s", keyName);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DictKeyDO> PtrDictKeyDO;

#endif // !_DICT_KEY_DO_
