#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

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

#include "Mapper.h"
#include "domain/do/selection/AreaDO.h"
#include <cstdint>
#include <utility>

/**
 * ResultSet mapper for selected columns of table t_area.
 */
class AreaMapper : public Mapper<PtrAreaDO>
{
public:
	PtrAreaDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<AreaDO>();
		data->setAreaCode(static_cast<std::uint32_t>(resultSet->getUInt("area_code")));
		data->setParentCode(static_cast<std::uint32_t>(resultSet->getUInt("parent_code")));
		data->setAreaName(resultSet->getString("area_name").asStdString());
		data->setDepth(static_cast<std::uint32_t>(resultSet->getUInt("depth")));
		return data;
	}
};

/**
 * ResultSet mapper for grouped direct child counts keyed by parent_code.
 */
class AreaChildCountMapper : public Mapper<std::pair<std::uint32_t, std::uint32_t>>
{
public:
	std::pair<std::uint32_t, std::uint32_t> mapper(ResultSet* resultSet) const override
	{
		return {
			static_cast<std::uint32_t>(resultSet->getUInt("parent_code")),
			static_cast<std::uint32_t>(resultSet->getUInt("child_count"))
		};
	}
};

#endif // !_AREA_MAPPER_
