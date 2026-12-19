#pragma once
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
#ifndef _EMPLOYEE_DAO_H_
#define _EMPLOYEE_DAO_H_

#include "BaseDAO.h"
#include "domain/do/employee/EmployeeDO.h"

class EmployeeDAO : public BaseDAO
{
public:
	// Query the on-job employee name list, optional fuzzy name and department filter
	std::list<PtrEmployeeDO> selectNameList(const std::string& actualName, uint64_t departmentId, uint64_t enterpriseId);
};

#endif // !_EMPLOYEE_DAO_H_
