/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/24 15:40:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "EmployeeDAO.h"
#include "EmployeeMapper.h"

std::list<PtrEmployeeDO> EmployeeDAO::selectNameList(const std::string& actualName, uint64_t departmentId, uint64_t enterpriseId)
{
	SqlParams params;
	// Explicit column list, no SELECT *; deleted, disabled and resigned employees are excluded
	std::string sql =
		"SELECT employee_id, actual_name FROM t_employee "
		"WHERE deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0 AND enterprise_id = ?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	if (!actualName.empty())
	{
		sql += " AND actual_name LIKE ?";
		const std::string keyword = "%" + actualName + "%";
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
	}
	if (departmentId > 0)
	{
		sql += " AND department_id = ?";
		SQLPARAMS_PUSH(params, "ull", uint64_t, departmentId);
	}
	// Safety cap to avoid oversized responses on empty conditions
	sql += " ORDER BY employee_id LIMIT 1000";
	return sqlSession->executeQuery<PtrEmployeeDO>(sql, EmployeeMapper(), params);
}
