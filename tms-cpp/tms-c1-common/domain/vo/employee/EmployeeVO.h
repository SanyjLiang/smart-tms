#pragma once
#ifndef _EMPLOYEE_VO_H_
#define _EMPLOYEE_VO_H_
#include "../../GlobalInclude.h"
#include "../../dto/employee/EmployeeDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)



// Response object: employee list
class EmployeeSelectJsonVO : public JsonVO<oatpp::List<EmployeeDTO::Wrapper>>
{
	DTO_INIT(EmployeeSelectJsonVO, JsonVO<oatpp::List<EmployeeDTO::Wrapper>>);
public:
	EmployeeSelectJsonVO() {
		this->data = {};
	}
	void addData(const EmployeeDTO::Wrapper& dto) {
		this->data->push_back(dto);
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_EMPLOYEE_SELECT_VO_H_