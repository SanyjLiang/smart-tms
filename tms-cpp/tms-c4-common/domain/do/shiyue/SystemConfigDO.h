#pragma once
#ifndef _SYSTEM_CONFIG_DO_
#define _SYSTEM_CONFIG_DO_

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
    static constexpr char CUSTOMER_SERVICE_TELEPHONE_KEY[] =
        "customer_service_telephone_numbers";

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

    SystemConfigDO(SystemConfigDO&&) = delete;
    SystemConfigDO& operator=(SystemConfigDO&&) = delete;
};

using PtrSystemConfigDO = std::shared_ptr<SystemConfigDO>;

#endif
