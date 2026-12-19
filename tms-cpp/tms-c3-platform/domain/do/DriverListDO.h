#pragma once

#ifndef _DRIVERLIST_DO_
#define _DRIVERLIST_DO_

#include "DoInclude.h"


class DriverListDO : public BaseDO {
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(std::string, driverName, DriverName);
	MYSQL_SYNTHESIZE(std::string, telephone, Telephone);
	MYSQL_SYNTHESIZE(std::string, vehicleClass, VehicleClass);

public:
	DriverListDO() : BaseDO("") {
		MYSQL_ADD_FIELD("driver_id", "ull", driverId);
		MYSQL_ADD_FIELD("driver_name", "s", driverName);
		MYSQL_ADD_FIELD("telephone", "s", telephone);
		MYSQL_ADD_FIELD("vehicle_class", "s", vehicleClass);
	}
};

typedef std::shared_ptr<DriverListDO> PtrDriverListDO;

#endif // !_DRIVERLIST_DO_