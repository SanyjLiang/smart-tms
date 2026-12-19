#pragma once
#ifndef _DRIVER_BANK_SERVICE_
#define _DRIVER_BANK_SERVICE_
#include "domain/vo/driver/DriverBankVO.h"
#include "domain/query/driver/DriverBankQuery.h"

class DriverBankService
{
public:
	// 查某司机的银行卡列表
	oatpp::List<DriverBankDTO::Wrapper> listByDriverId(const DriverBankQuery::Wrapper& query);
};
#endif