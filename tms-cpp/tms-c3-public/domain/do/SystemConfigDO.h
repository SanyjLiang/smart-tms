#pragma once
#ifndef _SYSTEMCONFIGDO_H_
#define	_SYSTEMCONFIGDO_H_

#include "DoInclude.h"
#include <cstdint>

// 系统参数配置数据模型
class SystemConfigDO : public BaseDO {

	// 配置唯一标识
	MYSQL_SYNTHESIZE(uint64_t, systemConfigId, SystemConfigId);
	// 配置名称
	MYSQL_SYNTHESIZE(std::string, configName, ConfigName);
	// 配置Key
	MYSQL_SYNTHESIZE(std::string, configKey, ConfigKey);
	// 配置Value
	MYSQL_SYNTHESIZE(std::string, configValue, ConfigValue);
	// 配置备注
	MYSQL_SYNTHESIZE(std::string, configRemark, ConfigRemark);
	// 上次更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	SystemConfigDO() : BaseDO("t_system_config") {

		MYSQL_ADD_FIELD_PK("system_config_id", "ull", systemConfigId);
		MYSQL_ADD_FIELD_NULLABLE("config_name", "s", configName, false);
		MYSQL_ADD_FIELD_NULLABLE("config_key", "s", configKey, false);
		MYSQL_ADD_FIELD_NULLABLE("config_value", "s", configValue, false);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", configRemark, true);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

typedef std::shared_ptr<SystemConfigDO> PtrSystemConfigDO;

#endif // !_SYSTEMCONFIGDO_H_