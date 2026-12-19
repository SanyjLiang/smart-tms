#include "stdafx.h"
#include "EmployeeNameDAO.h"
#include "EmployeeNameMapper.h"

std::list<PtrEmployeeDO> EmployeeNameDAO::selectByNameList(const EmployeeNameQuery::Wrapper& query)
{
	// 只查询未删除、未禁用、在职的员工
	string sql = "SELECT employee_id, actual_name FROM t_employee "
		"WHERE deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0";
	SqlParams params;

	if (query->actualName && !query->actualName.getValue("").empty())
	{
		sql += " AND actual_name LIKE CONCAT('%', ?, '%')";
		SQLPARAMS_PUSH(params, "s", std::string, query->actualName.getValue(""));
	}
	if (query->departmentId && query->departmentId.getValue(0) > 0)
	{
		sql += " AND department_id = ?";
		SQLPARAMS_PUSH(params, "ull", uint64_t, query->departmentId.getValue(0));
	}

	sql += " ORDER BY employee_id LIMIT 1000";
	return sqlSession->executeQuery<PtrEmployeeDO>(sql, EmployeeNameMapper(), params);
}
