/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/11/27 20:20:00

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
#include "AgreementDAO.h"
#include "AgreementMapper.h"

std::list<SystemConfigDO> AgreementDAO::selectByConfigKey(const std::string& configKey)
{
	// config_key is matched by index-friendly equality, LIMIT 1 avoids extra rows transfer.
	const std::string sql =
		"SELECT config_name, config_value, update_time "
		"FROM t_system_config WHERE config_key = ? LIMIT 1";

	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, configKey);
	return sqlSession->executeQuery<SystemConfigDO>(sql, AgreementMapper(), params);
}
