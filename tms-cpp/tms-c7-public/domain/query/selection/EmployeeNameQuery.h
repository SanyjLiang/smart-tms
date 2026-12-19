#pragma once
#ifndef _EMPLOYEE_NAME_QUERY_
#define _EMPLOYEE_NAME_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class EmployeeNameQuery : public oatpp::DTO
{
	DTO_INIT(EmployeeNameQuery, DTO);

	// 员工姓名模糊查询关键字（可选）
	DTO_FIELD(String, actualName);
	DTO_FIELD_INFO(actualName) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("namelist.field.actual_name");
	}

	// 部门 ID（可选）
	DTO_FIELD(UInt64, departmentId);
	DTO_FIELD_INFO(departmentId) {
		info->required = false;
		info->description = ZH_WORDS_GETTER("namelist.field.department_id");
	}

public:
	std::string validate()
	{
		if (departmentId && departmentId.getValue(0) == 0)
			return "departmentId must be positive.";
		if (actualName && actualName->size() > 30)
			return "actualName is too long.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif 
