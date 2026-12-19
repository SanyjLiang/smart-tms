#include "stdafx.h"
#include "EmployeeSelectDAO.h"
#include "EmployeeMapper.h"

std::list<EmployeeDO> EmployeeSelectDAO::selectByCondition(int64_t departmentId, const std::string& actualName)
{
	SqlParams params;

	std::string sql =
		"SELECT e.employee_id, e.actual_name"
		" FROM t_employee e"
		" WHERE e.deleted_flag = 0";

	// 部门，可选
	if (departmentId > 0)
	{
		sql += " AND e.department_id = ?";
		SQLPARAMS_PUSH(params, "ll", int64_t, departmentId);
	}

	// 姓名，可选模糊
	if (!actualName.empty())
	{
		sql += " AND e.actual_name LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + actualName + "%");
	}

	sql += " ORDER BY e.actual_name";

	return sqlSession->executeQuery<EmployeeDO>(sql, EmployeeMapper(), params);
}