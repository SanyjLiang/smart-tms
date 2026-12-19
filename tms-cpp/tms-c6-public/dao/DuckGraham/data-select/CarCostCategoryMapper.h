#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 ...
*/
#ifndef _CAR_COST_CATEGORY_MAPPER_
#define _CAR_COST_CATEGORY_MAPPER_

#include "Mapper.h"
#include "domain/do/DuckGraham/CarCostCategoryDO.h"

/**
 * Car cost category result set mapper
 */
class CarCostCategoryMapper : public Mapper<CarCostCategoryDO>
{
public:
    CarCostCategoryDO mapper(ResultSet* resultSet) const override
    {
        CarCostCategoryDO data;
        data.setCategoryId(resultSet->getInt64(1));
        data.setCostType(resultSet->getInt(2));
        data.setCategoryName(resultSet->getString(3));
        data.setPayMode(resultSet->getInt(4));
        data.setSort(resultSet->getInt(5));
        return data;
    }
};
#endif // !_CAR_COST_CATEGORY_MAPPER_