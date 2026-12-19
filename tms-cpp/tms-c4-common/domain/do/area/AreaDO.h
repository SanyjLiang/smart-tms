#pragma once

/*
 Copyright Zero One Star. All rights reserved.
 @Author: c4 team
 @Date: 2026/11/25
*/
#ifndef _AREA_DO_H_
#define _AREA_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Area table domain object.
 */
class AreaDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint32_t, areaCode, AreaCode);
    MYSQL_SYNTHESIZE(uint32_t, parentCode, ParentCode);
    MYSQL_SYNTHESIZE(string, areaName, AreaName);
    MYSQL_SYNTHESIZE(string, fullName, FullName);
    MYSQL_SYNTHESIZE(int, subCount, SubCount);
    MYSQL_SYNTHESIZE(int, depth, Depth);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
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

#endif // _AREA_DO_H_
