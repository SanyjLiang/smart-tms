#ifndef _VEHICLE_DAO_H_
#define _VEHICLE_DAO_H_

#include "stdafx.h"
#include "BaseDAO.h"
#include "domain/do/data_selection/VehicleDO.h"
#include "domain/query/data_selection/DataSelectionQueries.h"

class VehicleDAO : public BaseDAO
{
public:
    uint64_t count(const VehicleQuery::Wrapper& query, uint64_t enterpriseId);
    std::list<PtrVehicleDO> selectAll(const VehicleQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
