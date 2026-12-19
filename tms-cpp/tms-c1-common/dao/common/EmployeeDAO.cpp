/*
 Copyright Zero One Star. All rights reserved.

 @Author: zero-one
 @Date: 2025/11/20 11:20:00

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

std::string EmployeeDAO::queryEnterpriseId(const std::string& employeeId)
{
    if (employeeId.empty()) return "";

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, employeeId);

    string sql = "SELECT enterprise_id FROM t_employee "
                 "WHERE employee_id = ? AND deleted_flag = 0 LIMIT 1";
    return sqlSession->executeQueryOne<std::string>(sql, EnterpriseIdMapper(), params);
}
