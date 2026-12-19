#ifndef _AREA_DO_H_
#define _AREA_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

/*
 * Area data object, maps to t_area.
 * Used by the child area name list interface (not paged).
 *
 * Columns of zo_tms.t_area:
 *   area_code   int unsigned  PK  area code
 *   parent_code int unsigned      parent code, 0 means the top level
 *   area_name   varchar(20)       area name
 *   full_name   varchar(50)       full area name
 *   depth       tinyint unsigned  level, 1 province 2 city 3 district
 *
 * subCount is not a column, it is the direct child count of the DAO subquery.
 */
class AreaDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(string, areaCode, AreaCode);
    MYSQL_SYNTHESIZE(string, parentCode, ParentCode);
    MYSQL_SYNTHESIZE(string, areaName, AreaName);
    // Direct child count, filled by the DAO subquery and not mapped here
    MYSQL_SYNTHESIZE(int, subCount, SubCount);

    AreaDO() : BaseDO("t_area")
    {
        // Only the real columns are registered, subCount has no column
        MYSQL_ADD_FIELD("area_code", "s", areaCode);
        MYSQL_ADD_FIELD("parent_code", "s", parentCode);
        MYSQL_ADD_FIELD("area_name", "s", areaName);
    }
};

typedef std::shared_ptr<AreaDO> PtrAreaDO;

#endif
