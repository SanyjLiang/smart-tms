#include "stdafx.h"
#include "NameListService.h"
#include "service/selection/OilCardNameService.h"
#include "service/selection/DriverBankNameService.h"
#include "service/selection/EmployeeNameService.h"

oatpp::List<OilCardNameDTO::Wrapper> NameListService::queryOilCardNames(
	const OilCardNameQuery::Wrapper& query)
{
	OilCardNameService service;
	return service.queryOilCardNames(query);
}

oatpp::List<DriverBankNameDTO::Wrapper> NameListService::queryDriverBankNames(
	const DriverBankNameQuery::Wrapper& query)
{
	DriverBankNameService service;
	return service.queryDriverBankNames(query);
}

oatpp::List<EmployeeNameDTO::Wrapper> NameListService::queryEmployeeNames(
	const EmployeeNameQuery::Wrapper& query)
{
	EmployeeNameService service;
	return service.queryEmployeeNames(query);
}
