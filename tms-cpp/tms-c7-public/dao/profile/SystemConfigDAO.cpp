/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/29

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
#include "SystemConfigMapper.h"

PtrSystemConfigDO SystemConfigDAO::selectByKey(const std::string& configKey)
{
    sqlSession->setCharset("utf8mb4");
    const std::string sql =
        "SELECT system_config_id, config_name, config_key, config_value, "
        "IFNULL(remark, '') AS remark "
        "FROM t_system_config WHERE config_key = ? ORDER BY system_config_id DESC LIMIT 1";
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, configKey);
    return sqlSession->executeQueryOne<PtrSystemConfigDO>(
        sql, SystemConfigMapper(), params);
}
