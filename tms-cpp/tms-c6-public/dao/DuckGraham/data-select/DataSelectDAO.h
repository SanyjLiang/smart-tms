#pragma once
/* ... 版权头 ... */
#ifndef _DATA_SELECT_DAO_
#define _DATA_SELECT_DAO_
#include "BaseDAO.h"
#include "domain/do/DuckGraham/CarCostCategoryDO.h"
#include "domain/query/DuckGraham/data-select/DataSelectQuery.h"

class DataSelectDAO : public BaseDAO
{
public:
    // Query the in-transit cost category list by optional conditions
    std::list<CarCostCategoryDO> selectCostCategories(const DataSelectQuery::Wrapper& query);
};
#endif // !_DATA_SELECT_DAO_