#include "stdafx.h"
#include "EmployeeNameService.h"
#include "dao/selection/EmployeeNameDAO.h"

oatpp::List<EmployeeNameDTO::Wrapper> EmployeeNameService::queryEmployeeNames(
	const EmployeeNameQuery::Wrapper& query)
{
	auto result = oatpp::List<EmployeeNameDTO::Wrapper>::createShared();

	EmployeeNameDAO dao;
	for (const auto& row : dao.selectByNameList(query))
	{
		auto dto = EmployeeNameDTO::createShared();
		dto->employeeId = row->getEmployeeId();
		dto->actualName = oatpp::String(row->getActualName());
		result->push_back(dto);
	}
	return result;
}
