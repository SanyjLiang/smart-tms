#pragma once
#ifndef _EMPLOYEE_NAME_DAO_
#define _EMPLOYEE_NAME_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/EmployeeDO.h"
#include "domain/query/selection/EmployeeNameQuery.h"

class EmployeeNameDAO : public BaseDAO
{
public:
	std::list<PtrEmployeeDO> selectByNameList(const EmployeeNameQuery::Wrapper& query);
};

#endif
