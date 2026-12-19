
#include "stdafx.h"
#include "OilExpenseController.h"
#include "service/Plain/oilexpense/OilExpenseService.h"


OilExpenseJsonVO::Wrapper OilExpenseController::execAddOilExpense(const OilExpenseAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = OilExpenseJsonVO::createShared();

	if (!dto)
	{
		jvo->init(nullptr, ResultStatus("request body is required", RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	// Check the required fields of the request.
	std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		jvo->init(nullptr, ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	// The service inserts the record and returns the stored row, an empty message means success.
	OilExpenseDTO::Wrapper result;
	errmsg = OilExpenseService::addOilPay(dto, payload, result);
	if (!errmsg.empty())
	{
		jvo->init(nullptr, ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	jvo->success(result);
	return jvo;
}

OilExpenseJsonVO::Wrapper OilExpenseController::execModifyOilExpense(const OilExpenseDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = OilExpenseJsonVO::createShared();

	if (!dto)
	{
		jvo->init(nullptr, ResultStatus("request body is required", RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	// Validate the request fields through the DTO.
	std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		jvo->init(nullptr, ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	// The service updates the record and returns the stored row, an empty message means success.
	OilExpenseDTO::Wrapper result;
	errmsg = OilExpenseService::modifyOilPay(dto, result);
	if (!errmsg.empty())
	{
		jvo->init(nullptr, ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}

	jvo->success(result);
	return jvo;
}
