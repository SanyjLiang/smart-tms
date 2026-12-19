
#pragma once
//你好
#ifndef _Employee_DO_
#define _Employee_DO_


#include "../DoInclude.h"


class EmployeeBankDO : public BaseDO
{
	//角色id
	MYSQL_SYNTHESIZE(string, role_id, Role_id);
	// 员工id
	MYSQL_SYNTHESIZE(string, employeeId, EmployeeId);
	//员工名 应该是需要 t_employee 表找到名字
	MYSQL_SYNTHESIZE(string, actual_name, Actual_name);
public:
	EmployeeBankDO() :BaseDO("t_role_employee")
	{
		MYSQL_ADD_FIELD_PK("role_id","i",role_id);
		MYSQL_ADD_FIELD("employee_id", "i", EmployeeId);
		
	}
};

typedef std::shared_ptr<EmployeeDO> EmployeeDO;
#endif // !_DRIVER_BANK_VO_