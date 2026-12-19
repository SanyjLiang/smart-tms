/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
 @Date: 2026/11/28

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
#include "stdafx.h"
#include "SystemConfigDAO.h"

namespace
{
    class SystemConfigMapper : public Mapper<PtrSystemConfigDO>
    {
    public:
        PtrSystemConfigDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<SystemConfigDO>();
            data->setSystemConfigId(rs->getInt64("system_config_id"));
            data->setConfigName(rs->getString("config_name"));
            data->setConfigKey(rs->getString("config_key"));
            data->setConfigValue(rs->getString("config_value"));
            data->setRemark(rs->getString("remark"));
            data->setUpdateTime(rs->getString("update_time"));
            data->setCreateTime(rs->getString("create_time"));
            return data;
        }
    };
}

PtrSystemConfigDO SystemConfigDAO::queryByKey(const std::string& configKey)
{
    const std::string sql = "SELECT system_config_id,config_name,config_key,config_value,remark,update_time,create_time "
                            "FROM t_system_config WHERE config_key=? LIMIT 1";
    return sqlSession->executeQueryOne<PtrSystemConfigDO>(sql, SystemConfigMapper(), "%s", configKey);
}
