#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _SYSTEM_CONFIG_MAPPER_H_
#define _SYSTEM_CONFIG_MAPPER_H_

#include "Mapper.h"
#include "domain/do/systemconfig/SystemConfigDO.h"

class SystemConfigMapper : public Mapper<PtrSystemConfigDO>
{
public:
    PtrSystemConfigDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<SystemConfigDO>();
        data->setSystemConfigId(resultSet->getUInt64("system_config_id"));
        data->setConfigName(resultSet->getString("config_name"));
        data->setConfigKey(resultSet->getString("config_key"));
        data->setConfigValue(resultSet->getString("config_value"));
        if (!resultSet->isNull("remark"))
        {
            data->setRemark(resultSet->getString("remark"));
        }
        if (!resultSet->isNull("update_time"))
        {
            data->setUpdateTime(resultSet->getString("update_time"));
        }
        data->setCreateTime(resultSet->getString("create_time"));
        return data;
    }
};

#endif // !_SYSTEM_CONFIG_MAPPER_H_
