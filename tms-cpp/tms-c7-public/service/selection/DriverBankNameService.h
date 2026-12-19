#pragma once

#ifndef _DRIVER_BANK_NAME_SERVICE_
#define _DRIVER_BANK_NAME_SERVICE_

#include "domain/query/selection/DriverBankNameQuery.h"
#include "domain/dto/selection/DriverBankNameDTO.h"

class DriverBankNameService
{
public:
	oatpp::List<DriverBankNameDTO::Wrapper> queryDriverBankNames(const DriverBankNameQuery::Wrapper& query);
};

#endif 
