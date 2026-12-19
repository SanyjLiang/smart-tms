#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Your Name
 @Date: 2026/11/20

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
#ifndef _EMPLOYEE_NAME_DTO_
#define _EMPLOYEE_NAME_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Response item of employee name list.
 * Fields map to columns of table t_employee,
 * departmentName is an extended field joined from t_department.
 * Field default values act as Swagger response examples.
 */
class EmployeeNameDTO : public oatpp::DTO
{
	DTO_INIT(EmployeeNameDTO, DTO);

	// 员工 ID（t_employee.employee_id）
	DTO_FIELD(UInt64, employeeId) = 3001ULL;
	DTO_FIELD_INFO(employeeId) {
		info->description = ZH_WORDS_GETTER("namelist.field.employee_id");
	}

	// 员工姓名（t_employee.actual_name）
	DTO_FIELD(String, actualName) = "";
	DTO_FIELD_INFO(actualName) {
		info->description = ZH_WORDS_GETTER("namelist.field.actual_name");
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_EMPLOYEE_NAME_DTO_
