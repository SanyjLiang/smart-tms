#include "stdafx.h"
#include "NameListController.h"
#include "service/selection/NameListService.h"

OilCardNameListJsonVO::Wrapper NameListController::execQueryOilCardNames(const OilCardNameQuery::Wrapper& query)
{
	auto jvo = OilCardNameListJsonVO::createShared();

	std::string errmsg = query->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = errmsg.c_str();
		return jvo;
	}

	NameListService service;
	jvo->success(service.queryOilCardNames(query));
	return jvo;
}

DriverBankNameListJsonVO::Wrapper NameListController::execQueryDriverBankNames(const DriverBankNameQuery::Wrapper& query)
{
	auto jvo = DriverBankNameListJsonVO::createShared();

	std::string errmsg = query->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = errmsg.c_str();
		return jvo;
	}

	NameListService service;
	jvo->success(service.queryDriverBankNames(query));
	return jvo;
}

EmployeeNameListJsonVO::Wrapper NameListController::execQueryEmployeeNames(const EmployeeNameQuery::Wrapper& query)
{
	auto jvo = EmployeeNameListJsonVO::createShared();

	std::string errmsg = query->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = errmsg.c_str();
		return jvo;
	}

	NameListService service;
	jvo->success(service.queryEmployeeNames(query));
	return jvo;
}
