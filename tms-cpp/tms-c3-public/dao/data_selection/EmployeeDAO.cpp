/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/30 23:50:00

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

std::list<EmployeeDO> EmployeeDAO::selectByCondition(const std::string& actualName, int64_t departmentId, int64_t enterpriseId)
{
    // Only active employees of the enterprise can be selected by the business forms
    std::string sql =
        "SELECT employee_id, actual_name, department_id "
        "FROM t_employee "
        "WHERE deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0 "
        "AND enterprise_id = ?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

    // departmentId 0 means all departments
    if (departmentId > 0)
    {
        sql += " AND department_id = ?";
        SQLPARAMS_PUSH(params, "ll", int64_t, departmentId);
    }
    // actualName is optional and matches the real name fuzzily
    if (!actualName.empty())
    {
        sql += " AND actual_name LIKE CONCAT('%', ?, '%')";
        SQLPARAMS_PUSH(params, "s", std::string, actualName);
    }
    sql += " ORDER BY employee_id";

    return sqlSession->executeQuery<EmployeeDO>(sql, EmployeeMapper(), params);
}
