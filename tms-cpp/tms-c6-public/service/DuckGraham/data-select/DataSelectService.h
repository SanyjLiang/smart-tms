#pragma once
/* ... 版权头 ... */
#ifndef _DATA_SELECT_SERVICE_
#define _DATA_SELECT_SERVICE_
#include "domain/vo/DuckGraham/data-select/InTransitCostItemListVO.h"
#include "domain/query/DuckGraham/data-select/DataSelectQuery.h"

class DataSelectService
{
public:
    // Query the in-transit cost category list by optional conditions
    InTransitCostItemListVO::Wrapper getInTransitCostItemList(const DataSelectQuery::Wrapper& query);
};
#endif // !_DATA_SELECT_SERVICE_