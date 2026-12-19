#pragma once

#ifndef _EMPLOYEE_NAME_SERVICE_
#define _EMPLOYEE_NAME_SERVICE_

#include "domain/query/selection/EmployeeNameQuery.h"
#include "domain/dto/selection/EmployeeNameDTO.h"

class EmployeeNameService
{
public:
	oatpp::List<EmployeeNameDTO::Wrapper> queryEmployeeNames(const EmployeeNameQuery::Wrapper& query);
};

#endif 
