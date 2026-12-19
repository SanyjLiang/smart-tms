#pragma once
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
#ifndef _AGREEMENT_MAPPER_
#define _AGREEMENT_MAPPER_

#include "Mapper.h"
#include "../../domain/do/SystemConfigDO.h"
#include <string>

/**
 * Result set mapper of t_system_config, only maps the columns used by agreement interfaces.
 */
class AgreementMapper : public Mapper<SystemConfigDO>
{
public:
	SystemConfigDO mapper(ResultSet* resultSet) const override
	{
		SystemConfigDO data;
		data.setConfigName(GetText(resultSet, "config_name"));
		data.setConfigValue(GetText(resultSet, "config_value"));
		data.setUpdateTime(GetText(resultSet, "update_time"));
		return data;
	}
private:
	// Read a nullable text column and normalize NULL to an empty string.
	static std::string GetText(ResultSet* resultSet, const char* columnLabel)
	{
		if (resultSet->isNull(columnLabel))
			return "";
		return resultSet->getString(columnLabel);
	}
};

#endif // !_AGREEMENT_MAPPER_
