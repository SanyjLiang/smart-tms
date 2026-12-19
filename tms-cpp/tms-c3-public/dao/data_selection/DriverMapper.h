#pragma once

#include <string>
#include "Mapper.h"
#include "domain/do/DriverDO.h"

// Result set mapper for t_driver.
class DriverMapper : public Mapper<PtrDriverDO>
{
public:
	PtrDriverDO mapper(ResultSet* resultSet) const override
	{
		PtrDriverDO driverDO = std::make_shared<DriverDO>();
		driverDO->setDriverId(resultSet->getUInt64("driver_id"));
		driverDO->setDriverName(GetText(resultSet, "driver_name"));
		driverDO->setTelephone(GetText(resultSet, "telephone"));
		return driverDO;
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
