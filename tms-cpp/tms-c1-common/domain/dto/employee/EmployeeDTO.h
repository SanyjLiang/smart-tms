#pragma once

#ifndef _EMPLOYEE_DTO_H_
#define _EMPLOYEE_DTO_H_


#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 人员名称（C8 平台契约：employeeId + actualName）
 */
class EmployeeDTO : public oatpp::DTO
{
	DTO_INIT(EmployeeDTO, DTO);
	// 人员ID
	DTO_FIELD(Int64, employeeId);
	DTO_FIELD_INFO(employeeId) {
		info->description = ZH_WORDS_GETTER("employee.id");
	}
	// 人员姓名
	DTO_FIELD(String, actualName);
	DTO_FIELD_INFO(actualName) {
		info->description = ZH_WORDS_GETTER("employee.name");
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_EMPLOYEE_DTO_H_