#pragma once

#include <string>
#include "Mapper.h"
#include "domain/do/ShipperDO.h"

// Result set mapper for t_fleet.
class ShipperMapper : public Mapper<PtrShipperDO>
{
public:
	PtrShipperDO mapper(ResultSet* resultSet) const override
	{
		PtrShipperDO shipperDO = std::make_shared<ShipperDO>();
		shipperDO->setShipperId(resultSet->getUInt64("shipper_id"));
		shipperDO->setConsignor(GetText(resultSet, "consignor"));
		return shipperDO;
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
