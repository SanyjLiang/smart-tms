#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 21:20:00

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
#ifndef _AREA_DO_
#define _AREA_DO_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Region database entity mapped to table t_area.
 */
class AreaDO : public BaseDO
{
	// Region code
	MYSQL_SYNTHESIZE(std::uint32_t, areaCode, AreaCode);
	// Parent region code
	MYSQL_SYNTHESIZE(std::uint32_t, parentCode, ParentCode);
	// Region short name
	MYSQL_SYNTHESIZE(std::string, areaName, AreaName);
	// Region full name
	MYSQL_SYNTHESIZE(std::string, fullName, FullName);
	// Region depth level (1: province, 2: city, 3: district/county)
	MYSQL_SYNTHESIZE(std::uint32_t, depth, Depth);
	// Last update time
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// Creation time
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	AreaDO() : BaseDO("t_area")
	{
		MYSQL_ADD_FIELD_PK("area_code", "ui", areaCode);
		MYSQL_ADD_FIELD_NULLABLE("parent_code", "ui", parentCode, false);
		MYSQL_ADD_FIELD_NULLABLE("area_name", "s", areaName, false);
		MYSQL_ADD_FIELD_NULLABLE("full_name", "s", fullName, false);
		MYSQL_ADD_FIELD_NULLABLE("depth", "ui", depth, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

// Smart pointer alias for AreaDO
typedef std::shared_ptr<AreaDO> PtrAreaDO;

#endif // !_AREA_DO_
