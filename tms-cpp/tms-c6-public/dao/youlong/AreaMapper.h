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
#ifndef _AREA_MAPPER_
#define _AREA_MAPPER_

#include <string>
#include "Mapper.h"
#include "../../domain/do/youlong/AreaDO.h"

/**
 * Row mapper for the area columns of t_area.
 * Column order: area_code, parent_code, area_name, full_name, depth.
 */
class AreaMapper : public Mapper<PtrAreaDO>
{
public:
	PtrAreaDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<AreaDO>();
		data->setAreaCode(resultSet->isNull(1) ? std::string() : std::string(resultSet->getString(1)));
		data->setParentCode(resultSet->isNull(2) ? std::string() : std::string(resultSet->getString(2)));
		data->setAreaName(resultSet->isNull(3) ? std::string() : std::string(resultSet->getString(3)));
		data->setFullName(resultSet->isNull(4) ? std::string() : std::string(resultSet->getString(4)));
		data->setDepth(resultSet->isNull(5) ? 0 : resultSet->getInt(5));
		return data;
	}
};

#endif // !_AREA_MAPPER_