#pragma once
#ifndef _FLEETDAO_H_
#define _FLEETDAO_H_
#include "BaseDAO.h"
#include "domain/do/FleetDO.h"
#include "domain/do/FleetBankDO.h"
#include "domain/query/FleetQuery.h"
#include <cstdint>
#include <list>
#include "FleetVehicleMapper.h"

/**
 * Data access object of the fleet tables.
 */
class FleetDAO : public BaseDAO
{
private:
	// Build the shared WHERE clause of the fleet count and page queries
	std::string queryConditionBuilder(const FleetQuery::Wrapper& query, SqlParams& params);
public:
	// Soft delete a fleet: only records with deleted_flag = 0 can be deleted
	int deleteFleet(const FleetDO& data);
	// Audit a fleet
	int auditFleet(const FleetDO& data);
	// List all vehicles of the fleet
	std::list<PtrVehicleDO> listAllFleetVehicle(const uint64_t& fleetId, const uint64_t& enterpriseId);
	// Count the fleets matching the query condition
	uint64_t count(const FleetQuery::Wrapper& query);
	// Query one page of fleets matching the query condition
	std::list<PtrFleetDO> selectWithPage(const FleetQuery::Wrapper& query);
	// Query one fleet by id, deleted records are ignored
	PtrFleetDO selectById(uint64_t fleetId);
	// Query all bank cards of one fleet
	std::list<PtrFleetBankDO> selectBanksByFleetId(uint64_t fleetId);
};

#endif // !_FLEETDAO_H_
