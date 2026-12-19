#pragma once
#ifndef _SYSTEM_CONFIG_MAPPER_H_
#define _SYSTEM_CONFIG_MAPPER_H_

#include "Mapper.h"
#include "domain/do/shiyue/SystemConfigDO.h"

class SystemConfigMapper : public Mapper<PtrSystemConfigDO>
{
public:
    PtrSystemConfigDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<SystemConfigDO>();
        data->setSystemConfigId(resultSet->getInt64("system_config_id"));
        data->setConfigName(resultSet->getString("config_name"));
        data->setConfigKey(resultSet->getString("config_key"));
        data->setConfigValue(resultSet->getString("config_value"));
        data->setRemark(
            resultSet->isNull("remark")
                ? std::string()
                : resultSet->getString("remark").asStdString()
        );
        data->setUpdateTime(
            resultSet->isNull("update_time")
                ? std::string()
                : resultSet->getString("update_time").asStdString()
        );
        data->setCreateTime(resultSet->getString("create_time"));
        return data;
    }
};

#endif // !_SYSTEM_CONFIG_MAPPER_H_
