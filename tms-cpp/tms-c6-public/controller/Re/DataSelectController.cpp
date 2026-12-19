#include "stdafx.h"
#include "DataSelectController.h"
#include "service/Re/DataSelectBasicService.h"

VehicleNamePageJsonVO::Wrapper ReDataSelectController::execQueryVehicleNames(const VehicleNameQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto result = VehicleNamePageJsonVO::createShared();
	if (!query || query->pageIndex.getValue(0) == 0 || query->pageIndex.getValue(0) > 1000000 || query->pageSize.getValue(0) == 0 || query->pageSize.getValue(0) > 100)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	if (query->vehicleNumber && query->vehicleNumber.getValue("").size() > 100)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	try
	{
		if (std::stoll(payload.getId()) <= 0)
		{
			result->init(nullptr, RS_PARAMS_INVALID);
			return result;
		}
		result->success(DataSelectBasicService().queryVehicleNames(query, payload));
	}
	catch (const std::invalid_argument&)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
	}
	catch (const std::out_of_range&)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
	}
	catch (const std::exception&)
	{
		result->init(nullptr, RS_FAIL);
	}
	return result;
}

EmployeeNameListJsonVO::Wrapper ReDataSelectController::execQueryEmployeeNames(const EmployeeNameQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto result = EmployeeNameListJsonVO::createShared();
	if (!query || (query->actualName && query->actualName.getValue("").size() > 30))
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	try
	{
		if (std::stoll(payload.getId()) <= 0)
		{
			result->init(nullptr, RS_PARAMS_INVALID);
			return result;
		}
		result->success(DataSelectBasicService().queryEmployeeNames(query, payload));
	}
	catch (const std::invalid_argument&)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
	}
	catch (const std::out_of_range&)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
	}
	catch (const std::exception&)
	{
		result->init(nullptr, RS_FAIL);
	}
	return result;
}