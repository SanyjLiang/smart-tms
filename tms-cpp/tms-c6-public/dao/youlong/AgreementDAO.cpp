/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/30 20:00:00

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

PtrSystemConfigDO AgreementDAO::selectByConfigKey(const std::string& configKey)
{
	// Only the columns needed by the caller are fetched, no SELECT *.
	std::string sql = "SELECT system_config_id, config_name, config_key, config_value"
		" FROM t_system_config WHERE config_key = ?"
		" LIMIT 1";

	std::string keyValue = configKey;
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, keyValue);

	return sqlSession->executeQueryOne<PtrSystemConfigDO>(sql, AgreementMapper(), params);
}