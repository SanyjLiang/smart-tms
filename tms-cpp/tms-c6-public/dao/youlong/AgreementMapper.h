#pragma once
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
#ifndef _AGREEMENT_MAPPER_
#define _AGREEMENT_MAPPER_

#include <string>
#include "Mapper.h"
#include "../../domain/do/youlong/SystemConfigDO.h"

/**
 * Row mapper for the agreement columns of t_system_config.
 * Column order: system_config_id, config_name, config_key, config_value.
 */
class AgreementMapper : public Mapper<PtrSystemConfigDO>
{
public:
	PtrSystemConfigDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<SystemConfigDO>();
		data->setSystemConfigId(resultSet->isNull(1) ? std::string() : std::string(resultSet->getString(1)));
		data->setConfigName(resultSet->isNull(2) ? std::string() : std::string(resultSet->getString(2)));
		data->setConfigKey(resultSet->isNull(3) ? std::string() : std::string(resultSet->getString(3)));
		data->setConfigValue(resultSet->isNull(4) ? std::string() : std::string(resultSet->getString(4)));
		return data;
	}
};

#endif // !_AGREEMENT_MAPPER_