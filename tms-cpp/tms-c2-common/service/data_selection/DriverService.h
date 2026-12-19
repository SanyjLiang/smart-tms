#ifndef _DRIVER_SERVICE_H_
#define _DRIVER_SERVICE_H_

#include "stdafx.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/vo/DriverJsonVO.h"

class DriverService
{
public:
    DriverJsonVO::Wrapper queryDriverPage(const DriverQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
