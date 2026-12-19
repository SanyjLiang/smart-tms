#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/25 02:17:00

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

#include <cstdint>
#include "DoInclude.h"

/**
 * Data object of the t_area table, the area dictionary shared by all modules.
 * One row is one area and parent_code builds the province / city / county tree,
 * so the model can serve any area based query, not only the data select ones.
 */
class AreaDO : public BaseDO
{
    // Area code, primary key, int unsigned in database, never beyond the int range
    MYSQL_SYNTHESIZE(uint32_t, areaCode, AreaCode);
    // Parent area code, 0 means the top level
    MYSQL_SYNTHESIZE(uint32_t, parentCode, ParentCode);
    // Area name, such as Beijing
    MYSQL_SYNTHESIZE(std::string, areaName, AreaName);
    // Area full name, a hierarchy path joined by '|', such as Beijing|Beijing|Dongcheng
    MYSQL_SYNTHESIZE(std::string, fullName, FullName);
    // Area level, 1 province, 2 city, 3 county
    MYSQL_SYNTHESIZE(int, depth, Depth);
    // Number of direct children, computed by the area children query, not a table column
    MYSQL_SYNTHESIZE(int, subCount, SubCount);
    // Update time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    // Create time, datetime in database, format YYYY-MM-DD HH:MM:SS
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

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

#endif // !_AREA_DO_
