#pragma once
#ifndef C4_COMMON_SYSTEM_CONFIG_DO_H
#define C4_COMMON_SYSTEM_CONFIG_DO_H

#include "../DoInclude.h"
#include <cstdint>

class SystemConfigDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, systemConfigId, SystemConfigId);
    MYSQL_SYNTHESIZE(std::string, configName, ConfigName);
    MYSQL_SYNTHESIZE(std::string, configKey, ConfigKey);
    MYSQL_SYNTHESIZE(std::string, configValue, ConfigValue);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    static constexpr char USER_AGREEMENT_KEY[] = "user_agreement";
    static constexpr char PRIVACY_AGREEMENT_KEY[] = "privacy_agreement";

    SystemConfigDO() : BaseDO("t_system_config")
    {
        MYSQL_ADD_FIELD_PK("system_config_id", "ll", systemConfigId);
        MYSQL_ADD_FIELD_NULLABLE("config_name", "s", configName, false);
        MYSQL_ADD_FIELD_NULLABLE("config_key", "s", configKey, false);
        MYSQL_ADD_FIELD_NULLABLE("config_value", "s", configValue, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    SystemConfigDO(SystemConfigDO&&) = delete;
    SystemConfigDO& operator=(SystemConfigDO&&) = delete;
};

using PtrSystemConfigDO = std::shared_ptr<SystemConfigDO>;

#endif // C4_COMMON_SYSTEM_CONFIG_DO_H
