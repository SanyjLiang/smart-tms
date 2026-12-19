#pragma once
#ifndef _NAME_LIST_SERVICE_
#define _NAME_LIST_SERVICE_

#include "domain/query/selection/OilCardNameQuery.h"
#include "domain/query/selection/DriverBankNameQuery.h"
#include "domain/query/selection/EmployeeNameQuery.h"
#include "domain/dto/selection/OilCardNameDTO.h"
#include "domain/dto/selection/DriverBankNameDTO.h"
#include "domain/dto/selection/EmployeeNameDTO.h"

class NameListService
{
public:
	oatpp::List<OilCardNameDTO::Wrapper> queryOilCardNames(const OilCardNameQuery::Wrapper& query);
	oatpp::List<DriverBankNameDTO::Wrapper> queryDriverBankNames(const DriverBankNameQuery::Wrapper& query);
	oatpp::List<EmployeeNameDTO::Wrapper> queryEmployeeNames(const EmployeeNameQuery::Wrapper& query);
};

#endif 
