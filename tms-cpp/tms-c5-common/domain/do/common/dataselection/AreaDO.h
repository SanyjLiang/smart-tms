#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: T
 @Date: 2026/11/25 16:38:39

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
#ifndef _AREA_DO_H_
#define _AREA_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Area data object, mapped to table t_area.
 */
class AreaDO : public BaseDO
{
	// Primary key, Area code
	MYSQL_SYNTHESIZE(uint32_t, areaCode, AreaCode);
	// Parent code
	MYSQL_SYNTHESIZE(uint32_t, parentCode, ParentCode);
	// Area name
	MYSQL_SYNTHESIZE(string, areaName, AreaName);
	// Full name
	MYSQL_SYNTHESIZE(string, fullName, FullName);
	// Depth
	MYSQL_SYNTHESIZE(int, depth, Depth);
	// Computed column, the number of the child areas, it is not a table column
	MYSQL_SYNTHESIZE(int32_t, subCount, SubCount);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	AreaDO() : BaseDO("t_area")
	{
		MYSQL_ADD_FIELD_PK("area_code", "ui", areaCode);
		MYSQL_ADD_FIELD("parent_code", "ui", parentCode);
		MYSQL_ADD_FIELD("area_name", "s", areaName);
		MYSQL_ADD_FIELD("full_name", "s", fullName);
		MYSQL_ADD_FIELD("depth", "i", depth);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<AreaDO> PtrAreaDO;

#endif // !_AREA_DO_H_
