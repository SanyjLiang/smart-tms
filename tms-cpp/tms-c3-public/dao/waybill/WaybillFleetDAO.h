#pragma once

#include <algorithm>
#include <cstdint>
#include <string>

#include "BaseDAO.h"
#include "domain/do/FleetDO.h"

// Data access object which reads a fleet by its numeric primary key.
// The shared fleet selection DAO only supports paging by name, so a light
// dedicated query is used to resolve the fleet name of one waybill.
class WaybillFleetDAO : public BaseDAO
{
public:
	// Select the fleet id and the fleet name by the fleet id, nullptr if it does not exist
	PtrFleetDO selectById(int64_t fleetId);
};