#pragma once
#ifndef _FLEETITEM_DAO_
#define _FLEETITEM_DAO_

#include <cstdint>
#include <list>
#include <string>
#include "BaseDAO.h"
#include "domain/do/FleetItemDO.h"
#include "domain/do/DriverListDO.h"
#include "domain/query/FleetQuery.h"

class FleetItemDAO : public BaseDAO
{
private:
	// Build the shared WHERE clause for the driver list query
	std::string queryConditionBuilder(const DriverQuery::Wrapper& query, SqlParams& params);
public:
	// Delete only a vehicle association owned by the specified enterprise
	int deleteVehicleByFleetItemId(uint64_t fleetItemId, uint64_t enterpriseId);

	// Query the fleet id that owns a vehicle association, scoped to the enterprise
	uint64_t selectFleetIdByFleetItemId(uint64_t fleetItemId, uint64_t enterpriseId);

	// Count the distinct drivers matching the fleet condition
	uint64_t countDrivers(const DriverQuery::Wrapper& query);

	// Query one page of drivers matching the fleet condition
	std::list<PtrDriverListDO> selectDriverJoinWithPage(const DriverQuery::Wrapper& query);
};

#endif // !_FLEETITEM_DAO_
