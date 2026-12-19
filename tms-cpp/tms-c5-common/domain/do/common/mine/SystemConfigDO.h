#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
 @Date: 2026/11/25 16:38:39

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
#ifndef _SYSTEM_CONFIG_DO_H_
#define _SYSTEM_CONFIG_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * SystemConfig data object, mapped to table t_system_config.
 */
class SystemConfigDO : public BaseDO
{
	// Primary key, System config id
	MYSQL_SYNTHESIZE(int64_t, systemConfigId, SystemConfigId);
	// Config name
	MYSQL_SYNTHESIZE(string, configName, ConfigName);
	// Config key
	MYSQL_SYNTHESIZE(string, configKey, ConfigKey);
	// Config value
	MYSQL_SYNTHESIZE(string, configValue, ConfigValue);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	SystemConfigDO() : BaseDO("t_system_config")
	{
		MYSQL_ADD_FIELD_PK("system_config_id", "ll", systemConfigId);
		MYSQL_ADD_FIELD("config_name", "s", configName);
		MYSQL_ADD_FIELD("config_key", "s", configKey);
		MYSQL_ADD_FIELD("config_value", "s", configValue);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<SystemConfigDO> PtrSystemConfigDO;

#endif // !_SYSTEM_CONFIG_DO_H_
