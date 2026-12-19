#include "stdafx.h"
#include "NameSelectionController.h"
#include "QueryValidation.h"
#include "service/hermir/NameSelectionService.h"

DriverNamePageJsonVO::Wrapper NameSelectionController::execGetDriverNames(const QueryParams& queryParams)
{
	auto result = DriverNamePageJsonVO::createShared();
	auto query = DriverNameQuery::createShared();
	try
	{
		query->pageIndex = hermir::parsePositiveNumber(queryParams.get("pageIndex"), 1);
		query->pageSize = hermir::parsePositiveNumber(queryParams.get("pageSize"), 10);
		query->keyword = hermir::decodeQueryValue(queryParams.get("keyword"));
		if (!query->isValid()) throw std::invalid_argument("Invalid driver query");
	}
	catch (const std::invalid_argument&)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	try
	{
		result->success(NameSelectionService().listDrivers(query));
	}
	catch (const std::exception&)
	{
		result->init(nullptr, RS_SERVER_ERROR);
	}
	return result;
}

FleetNamePageJsonVO::Wrapper NameSelectionController::execGetFleetNames(const QueryParams& queryParams)
{
	auto result = FleetNamePageJsonVO::createShared();
	auto query = FleetNameQuery::createShared();
	try
	{
		query->pageIndex = hermir::parsePositiveNumber(queryParams.get("pageIndex"), 1);
		query->pageSize = hermir::parsePositiveNumber(queryParams.get("pageSize"), 10);
		query->keyword = hermir::decodeQueryValue(queryParams.get("keyword"));
		if (!query->isValid()) throw std::invalid_argument("Invalid fleet query");
	}
	catch (const std::invalid_argument&)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	try
	{
		result->success(NameSelectionService().listFleets(query));
	}
	catch (const std::exception&)
	{
		result->init(nullptr, RS_SERVER_ERROR);
	}
	return result;
}

DriverNamePageJsonVO::Wrapper NameSelectionController::createDriverExample()
{
	auto page = DriverNamePageDTO::createShared();
	page->initAll(1, 10, 1, 1, {DriverNameDTO::createShared()});
	auto result = DriverNamePageJsonVO::createShared();
	result->success(page);
	return result;
}

FleetNamePageJsonVO::Wrapper NameSelectionController::createFleetExample()
{
	auto page = FleetNamePageDTO::createShared();
	page->initAll(1, 10, 1, 1, {FleetNameDTO::createShared()});
	auto result = FleetNamePageJsonVO::createShared();
	result->success(page);
	return result;
}
