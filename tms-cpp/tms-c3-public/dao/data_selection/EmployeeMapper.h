#pragma once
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
#ifndef _EMPLOYEE_MAPPER_
#define _EMPLOYEE_MAPPER_

#include "Mapper.h"
#include "domain/do/EmployeeDO.h"

/**
 * Result set mapper of the employee name query.
 */
class EmployeeMapper : public Mapper<EmployeeDO>
{
public:
    EmployeeDO mapper(ResultSet* resultSet) const override
    {
        EmployeeDO data;
        data.setEmployeeId(resultSet->getUInt64("employee_id"));
        data.setActualName(resultSet->getString("actual_name").asStdString());
        data.setDepartmentId(resultSet->getUInt64("department_id"));
        return data;
    }
};

#endif // !_EMPLOYEE_MAPPER_
