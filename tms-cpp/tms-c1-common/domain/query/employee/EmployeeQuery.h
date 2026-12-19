#pragma once
#ifndef _EMPLOYEE_QUERY_H_
#define _EMPLOYEE_QUERY_H_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 人员名称列表查询（C8 平台契约）
 * departmentId、actualName 都是可选条件
 */
class EmployeeSelectQuery : public oatpp::DTO
{
	DTO_INIT(EmployeeSelectQuery, DTO);

	// 部门ID，可选
	DTO_FIELD(Int64, departmentId);
	DTO_FIELD_INFO(departmentId) {
		info->description = ZH_WORDS_GETTER("dataSelection.employee.departmentId");
	}
	// 人员姓名，模糊匹配，可选
	DTO_FIELD(String, actualName);
	DTO_FIELD_INFO(actualName) {
		info->description = ZH_WORDS_GETTER("dataSelection.employee.actualName");
	}

public:
	std::string validata()
	{
		// 两个条件都可选，无需校验
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif