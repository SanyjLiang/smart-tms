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
#ifndef _AREA_DO_
#define _AREA_DO_
#include "../DoInclude.h"

/**
 *  Area data object, maps to table t_area.
 */
class AreaDO : public BaseDO
{
    // area code
    MYSQL_SYNTHESIZE(string, areaCode, AreaCode);
    // parent area code, 0 means top level
    MYSQL_SYNTHESIZE(string, parentCode, ParentCode);
    // area short name
    MYSQL_SYNTHESIZE(string, areaName, AreaName);
    // area full name
    MYSQL_SYNTHESIZE(string, fullName, FullName);
    // level: 1 province, 2 city, 3 district
    MYSQL_SYNTHESIZE(int, depth, Depth);
    // update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
    AreaDO() : BaseDO("t_area")
    {
        MYSQL_ADD_FIELD_PK("area_code", "s", areaCode);
        MYSQL_ADD_FIELD("parent_code", "s", parentCode);
        MYSQL_ADD_FIELD("area_name", "s", areaName);
        MYSQL_ADD_FIELD("full_name", "s", fullName);
        MYSQL_ADD_FIELD("depth", "i", depth);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<AreaDO> PtrAreaDO;
#endif // !_AREA_DO_