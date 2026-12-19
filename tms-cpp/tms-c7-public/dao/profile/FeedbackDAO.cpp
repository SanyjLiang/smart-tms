/*
 Copyright Zero One Star. All rights reserved.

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
#include "FeedbackDAO.h"

namespace
{
class EmployeeDepartmentMapper : public Mapper<std::optional<uint64_t>>
{
public:
    std::optional<uint64_t> mapper(ResultSet* resultSet) const override
    {
        return resultSet->getUInt64("department_id");
    }
};
}

std::optional<uint64_t> FeedbackDAO::selectEmployeeDepartment(uint64_t employeeId)
{
    const std::string sql = "SELECT department_id FROM t_employee WHERE employee_id = ?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, employeeId);
    return sqlSession->executeQueryOne<std::optional<uint64_t>>(sql, EmployeeDepartmentMapper(), params);
}
