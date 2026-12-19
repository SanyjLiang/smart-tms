#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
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
#ifndef TMS_SYSTEMCONFIGDO_H
#define TMS_SYSTEMCONFIGDO_H

#include "../DoInclude.h"
#include <cstdint>

class SystemConfigDO : public BaseDO
{
    // Database column: system_config_id.
    MYSQL_SYNTHESIZE(uint64_t, systemConfigId, SystemConfigId);
    // Database column: config_name.
    MYSQL_SYNTHESIZE(std::string, configName, ConfigName);
    // Database column: config_key.
    MYSQL_SYNTHESIZE(std::string, configKey, ConfigKey);
    // Database column: config_value.
    MYSQL_SYNTHESIZE(std::string, configValue, ConfigValue);
    // Database column: remark.
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Database column: update_time.
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    // Database column: create_time.
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
public:
    SystemConfigDO() : BaseDO("t_system_config")
    {
        MYSQL_ADD_FIELD_PK("system_config_id", "ull", systemConfigId);
        MYSQL_ADD_FIELD_NULLABLE("config_name", "s", configName, false);
        MYSQL_ADD_FIELD_NULLABLE("config_key", "s", configKey, false);
        MYSQL_ADD_FIELD_NULLABLE("config_value", "s", configValue, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

using PtrSystemConfigDO = std::shared_ptr<SystemConfigDO>;

#endif // TMS_SYSTEMCONFIGDO_H
