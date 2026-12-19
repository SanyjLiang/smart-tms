#include "stdafx.h"
#include "EmployeeService.h"
#include "dao/employee/EmployeeSelectDAO.h"

oatpp::List<EmployeeDTO::Wrapper> EmployeeService::listByCondition(const EmployeeSelectQuery::Wrapper& query)
{
	auto list = oatpp::List<EmployeeDTO::Wrapper>::createShared();

	// 两个条件都可不传
	int64_t departmentId = query->departmentId ? query->departmentId.getValue(0) : 0;
	std::string actualName = query->actualName ? query->actualName.getValue("") : "";

	EmployeeSelectDAO dao;
	std::list<EmployeeDO> rows = dao.selectByCondition(departmentId, actualName);
	for (EmployeeDO& sub : rows)
	{
		auto dto = EmployeeDTO::createShared();
		dto->employeeId = sub.getEmployeeIdPtr() ? sub.getEmployeeId() : 0;
		dto->actualName = sub.getActualName();
		list->push_back(dto);
	}
	return list;
}