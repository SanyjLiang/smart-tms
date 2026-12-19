#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: liwo
 @Date: 2026/12/13 12:40:00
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

#include "../DoInclude.h"
#include <cstdint>

//系统配置表 t_system_config 的数据对象，用户协议与隐私条款都存在这张表
class SystemConfigDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, systemConfigId, SystemConfigId);
	MYSQL_SYNTHESIZE(string, configName, ConfigName);
	MYSQL_SYNTHESIZE(string, configKey, ConfigKey);
	MYSQL_SYNTHESIZE(string, configValue, ConfigValue);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	SystemConfigDO() : BaseDO("t_system_config")
	{
		MYSQL_ADD_FIELD_PK("system_config_id", "ull", systemConfigId);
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
