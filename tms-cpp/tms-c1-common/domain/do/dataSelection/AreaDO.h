#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/24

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

#include "../DoInclude.h"
#include <cstdint>

// Maps every column of t_area; unset pointers represent unassigned values.
class AreaDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::uint32_t, areaCode, AreaCode);
    MYSQL_SYNTHESIZE(std::uint32_t, parentCode, ParentCode);
    MYSQL_SYNTHESIZE(std::string, areaName, AreaName);
    MYSQL_SYNTHESIZE(std::string, fullName, FullName);
    MYSQL_SYNTHESIZE(std::uint32_t, depth, Depth);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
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

typedef std::shared_ptr<AreaDO> PtrAreaDO;

#endif // _AREA_DO_H_
