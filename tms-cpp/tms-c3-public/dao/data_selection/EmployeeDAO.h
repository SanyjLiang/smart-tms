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
#ifndef _EMPLOYEE_DAO_
#define _EMPLOYEE_DAO_

#include "BaseDAO.h"
#include "domain/do/EmployeeDO.h"

/**
 * Data access object of the employee name query.
 */
class EmployeeDAO : public BaseDAO
{
public:
    // Select the selectable employees of one enterprise, actualName matches the real name
    std::list<EmployeeDO> selectByCondition(const std::string& actualName, int64_t departmentId, int64_t enterpriseId);
};

#endif // !_EMPLOYEE_DAO_
