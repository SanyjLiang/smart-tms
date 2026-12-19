#pragma once
#ifndef _DRIVER_BANK_DAO_
#define _DRIVER_BANK_DAO_
#include "BaseDAO.h"
#include "domain/do/driver/DriverBankDO.h"

class DriverBankDAO : public BaseDAO
{
public:
	// Query bank cards of one driver
	std::list<DriverBankDO> selectByDriverId(int64_t driverId);
};
#endif
