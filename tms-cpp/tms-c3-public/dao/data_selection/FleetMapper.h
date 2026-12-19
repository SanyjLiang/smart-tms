#pragma once

#include <string>
#include "Mapper.h"
#include "domain/do/FleetDO.h"

// Result set mapper for t_fleet.
class FleetMapper : public Mapper<PtrFleetDO>
{
public:
	PtrFleetDO mapper(ResultSet* resultSet) const override
	{
		PtrFleetDO fleetDO = std::make_shared<FleetDO>();
		fleetDO->setFleetId(resultSet->getUInt64("fleet_id"));
		fleetDO->setFleetName(GetText(resultSet, "fleet_name"));
		fleetDO->setCaptainName(GetText(resultSet, "captain_name"));
		return fleetDO;
	}
private:
	// Read a nullable text column and normalize NULL to an empty string.
	static std::string GetText(ResultSet* resultSet, const char* columnLabel)
	{
		if (resultSet->isNull(columnLabel))
			return "";
		return resultSet->getString(columnLabel);
	}
};
