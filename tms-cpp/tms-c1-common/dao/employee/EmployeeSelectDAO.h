#pragma once
#ifndef _EMPLOYEE_SELECT_DAO_
#define _EMPLOYEE_SELECT_DAO_
#include "BaseDAO.h"
#include "domain/do/employee/EmployeeDO.h"

class EmployeeSelectDAO : public BaseDAO
{
public:
	// 按部门(可选) + 姓名(可选模糊) 查员工
	std::list<EmployeeDO> selectByCondition(int64_t departmentId, const std::string& actualName);
};
#endif