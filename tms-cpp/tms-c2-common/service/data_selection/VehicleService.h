#ifndef _VEHICLE_SERVICE_H_
#define _VEHICLE_SERVICE_H_

#include "stdafx.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/vo/VehicleJsonVO.h"

class VehicleService
{
public:
    VehicleJsonVO::Wrapper queryVehiclePage(const VehicleQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
