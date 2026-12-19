#ifndef _AREA_MAPPER_H_
#define _AREA_MAPPER_H_

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/AreaDO.h"

/*
 * Result set to AreaDO mapper.
 * Reads the columns with getString / getInt and fills the DO setters.
 */
class AreaMapper : public Mapper<PtrAreaDO>
{
public:
    PtrAreaDO mapper(ResultSet* resultSet) const override
    {
        PtrAreaDO areaDO = std::make_shared<AreaDO>();
        areaDO->setAreaCode(resultSet->getString("area_code"));
        areaDO->setParentCode(resultSet->getString("parent_code"));
        areaDO->setAreaName(resultSet->getString("area_name"));
        // Alias of the child count subquery
        areaDO->setSubCount(resultSet->getInt("sub_count"));
        return areaDO;
    }
};

#endif
