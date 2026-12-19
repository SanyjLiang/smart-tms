#include "stdafx.h"
#include "DataSelectionController_BetaBeta1412.h"
#include "service/dataSelection/DataSelectionService.h"
#include <cstdint>
#include <exception>
#include <iostream>
#include <string>

namespace
{
	const ResultStatus INVALID_QUERY_STATUS(
		"invalid data selection query parameters",
		9995);
	const ResultStatus QUERY_FAILED_STATUS(
		"data selection query failed",
		9994);

	template<typename TQuery>
	bool validatePagination(const oatpp::Object<TQuery>& query)
	{
		if (!query || !query->pageIndex || !query->pageSize)
		{
			return false;
		}

		const uint64_t pageIndex =
			static_cast<uint64_t>(query->pageIndex.getValue(0));
		const uint64_t pageSize =
			static_cast<uint64_t>(query->pageSize.getValue(0));
		return pageIndex > 0 &&
			pageIndex <= 1000000 &&
			pageSize > 0 &&
			pageSize <= 100;
	}

	bool exceedsLength(const oatpp::String& value, const size_t maxLength)
	{
		return value && value.getValue("").size() > maxLength;
	}
}

DriverJsonVO::Wrapper
DataSelectionController_BetaBeta1412::execQueryDriverPage(
	const DriverNameQuery::Wrapper& query)
{
	auto response = DriverJsonVO::createShared();
	if (!validatePagination(query) ||
		exceedsLength(query->driverName, 100) ||
		exceedsLength(query->telephone, 100))
	{
		response->init(nullptr, INVALID_QUERY_STATUS);
		return response;
	}

	try
	{
		response->success(
			DataSelectionService().queryDriverPage(query));
	}
	catch (const std::exception& error)
	{
		std::cerr << "Driver selection query failed: "
			<< error.what() << std::endl;
		response->init(nullptr, QUERY_FAILED_STATUS);
	}
	catch (...)
	{
		std::cerr << "Driver selection query failed: unknown error."
			<< std::endl;
		response->init(nullptr, QUERY_FAILED_STATUS);
	}
	return response;
}

VehicleJsonVO::Wrapper
DataSelectionController_BetaBeta1412::execQueryVehiclePage(
	const VehicleNameQuery::Wrapper& query)
{
	auto response = VehicleJsonVO::createShared();
	if (!validatePagination(query) ||
		exceedsLength(query->vehicleNumber, 100))
	{
		response->init(nullptr, INVALID_QUERY_STATUS);
		return response;
	}

	try
	{
		response->success(
			DataSelectionService().queryVehiclePage(query));
	}
	catch (const std::exception& error)
	{
		std::cerr << "Vehicle selection query failed: "
			<< error.what() << std::endl;
		response->init(nullptr, QUERY_FAILED_STATUS);
	}
	catch (...)
	{
		std::cerr << "Vehicle selection query failed: unknown error."
			<< std::endl;
		response->init(nullptr, QUERY_FAILED_STATUS);
	}
	return response;
}

TrailerNamePageJsonVO::Wrapper
DataSelectionController_BetaBeta1412::execQueryTrailerNames(
	const TrailerNameQuery::Wrapper& query)
{
	auto response = TrailerNamePageJsonVO::createShared();
	if (!validatePagination(query) ||
		exceedsLength(query->bracketNo, 200) ||
		(query->vehicleId && query->vehicleId.getValue(0) <= 0))
	{
		response->init(nullptr, INVALID_QUERY_STATUS);
		return response;
	}

	try
	{
		response->success(
			DataSelectionService().queryTrailerNames(query));
	}
	catch (const std::exception& error)
	{
		std::cerr << "Trailer selection query failed: "
			<< error.what() << std::endl;
		response->init(nullptr, QUERY_FAILED_STATUS);
	}
	catch (...)
	{
		std::cerr << "Trailer selection query failed: unknown error."
			<< std::endl;
		response->init(nullptr, QUERY_FAILED_STATUS);
	}
	return response;
}
