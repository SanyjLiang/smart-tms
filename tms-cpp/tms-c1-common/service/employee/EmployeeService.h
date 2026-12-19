#pragma once
#ifndef _EMPLOYEE_SERVICE_
#define _EMPLOYEE_SERVICE_
#include "domain/vo/employee/EmployeeVO.h"
#include "domain/query/employee/EmployeeQuery.h"

class EmployeeService
{
public:
	// 按部门(可选) + 姓名(可选) 查人员名称列表
	oatpp::List<EmployeeDTO::Wrapper> listByCondition(const EmployeeSelectQuery::Wrapper& query);
};
#endif