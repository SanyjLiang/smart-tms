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
#ifndef _DICT_VALUE_DO_
#define _DICT_VALUE_DO_

#include <cstdint>
#include "DoInclude.h"

/**
 * Data object of the t_dict_value table, the value part of the data dictionary.
 * Every value belongs to one dictionary key by dict_key_id.
 */
class DictValueDO : public BaseDO
{
    // Dictionary value id, primary key
    MYSQL_SYNTHESIZE(uint64_t, dictValueId, DictValueId);
    // Dictionary key id, the owner of this value
    MYSQL_SYNTHESIZE(uint64_t, dictKeyId, DictKeyId);
    // Dictionary value code
    MYSQL_SYNTHESIZE(std::string, valueCode, ValueCode);
    // Dictionary value name
    MYSQL_SYNTHESIZE(std::string, valueName, ValueName);
    // Remark, nullable in database
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Sort number of the value inside its dictionary key
    MYSQL_SYNTHESIZE(int, sort, Sort);
    // Deleted flag, 0 not deleted, 1 deleted
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // Update time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    // Create time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DictValueDO() : BaseDO("t_dict_value")
    {
        MYSQL_ADD_FIELD_PK("dict_value_id", "ull", dictValueId);
        MYSQL_ADD_FIELD("dict_key_id", "ull", dictKeyId);
        MYSQL_ADD_FIELD("value_code", "s", valueCode);
        MYSQL_ADD_FIELD("value_name", "s", valueName);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DictValueDO> PtrDictValueDO;

#endif // !_DICT_VALUE_DO_
