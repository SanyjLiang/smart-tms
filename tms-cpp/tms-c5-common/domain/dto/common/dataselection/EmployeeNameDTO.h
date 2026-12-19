#ifndef _EMPLOYEE_NAME_DTO_
#define _EMPLOYEE_NAME_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Employee name data transfer object, only the primary key and the
 * real name are exposed to the drop-down component of the mobile pages.
 */
class EmployeeNameDTO : public oatpp::DTO
{
	DTO_INIT(EmployeeNameDTO, DTO);
	// Primary key, mapped from t_employee.employee_id by the dao layer
	DTO_FIELD(Int64, employeeId);
	DTO_FIELD_INFO(employeeId) {
		info->description = ZH_WORDS_GETTER("employee.field.employeeId");
		info->required = true;
	}
	// Employee real name, mapped from t_employee.actual_name by the dao layer
	DTO_FIELD(String, actualName);
	DTO_FIELD_INFO(actualName) {
		info->description = ZH_WORDS_GETTER("employee.field.actualName");
		info->required = true;
	}
};

/**
 * Page data of the employee name list.
 */
class EmployeeNamePageDTO : public PageDTO<EmployeeNameDTO::Wrapper>
{
	DTO_INIT(EmployeeNamePageDTO, PageDTO<EmployeeNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_EMPLOYEE_NAME_DTO_