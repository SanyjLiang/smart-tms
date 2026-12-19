#include "stdafx.h"
#include "DataSelectionService.h"
#include "dao/dataSelection/DataSelectionDAO.h"
#include <cstdint>
#include <stdexcept>

namespace
{
	template<typename TQuery>
	void normalizePagination(const oatpp::Object<TQuery>& query)
	{
		if (!query->pageIndex || query->pageIndex.getValue(0) == 0)
		{
			query->pageIndex = 1;
		}
		if (!query->pageSize || query->pageSize.getValue(0) == 0)
		{
			query->pageSize = 10;
		}
		else if (query->pageSize.getValue(10) > 100)
		{
			query->pageSize = 100;
		}
	}

	template<typename TQuery>
	bool isBeyondLastPage(
		uint64_t total,
		const oatpp::Object<TQuery>& query)
	{
		const uint64_t pageSize =
			static_cast<uint64_t>(query->pageSize.getValue(10));
		const uint64_t pageCount =
			total / pageSize + (total % pageSize == 0 ? 0 : 1);
		return static_cast<uint64_t>(query->pageIndex.getValue(1)) >
			pageCount;
	}
}

DriverPageVO::Wrapper DataSelectionService::queryDriverPage(
	const DriverNameQuery::Wrapper& query)
{
	normalizePagination(query);
	auto page = DriverPageVO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;

	DataSelectionDAO dao;
	const uint64_t total = dao.countDrivers(query);
	page->total = v_int64(total);
	page->calcPages();
	if (total == 0 || isBeyondLastPage(total, query))
	{
		return page;
	}

	auto rows = dao.selectDriversWithPage(query);
	if (rows.empty())
	{
		throw std::runtime_error("Failed to load driver name list.");
	}

	for (auto& row : rows)
	{
		auto vo = DriverVO::createShared();
		vo->driverId = row.getDriverId();
		vo->driverName = row.getDriverName();
		vo->telephone = row.getTelephone();
		page->addData(vo);
	}
	return page;
}

VehiclePageVO::Wrapper DataSelectionService::queryVehiclePage(
	const VehicleNameQuery::Wrapper& query)
{
	normalizePagination(query);
	auto page = VehiclePageVO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;

	DataSelectionDAO dao;
	const uint64_t total = dao.countVehicles(query);
	page->total = v_int64(total);
	page->calcPages();
	if (total == 0 || isBeyondLastPage(total, query))
	{
		return page;
	}

	auto rows = dao.selectVehiclesWithPage(query);
	if (rows.empty())
	{
		throw std::runtime_error("Failed to load vehicle name list.");
	}

	for (auto& row : rows)
	{
		auto vo = VehicleVO::createShared();
		vo->vehicleId = row.getVehicleId();
		vo->vehicleNumber = row.getVehicleNumber();
		page->addData(vo);
	}
	return page;
}

TrailerNamePageDTO::Wrapper DataSelectionService::queryTrailerNames(
	const TrailerNameQuery::Wrapper& query)
{
	normalizePagination(query);
	auto page = TrailerNamePageDTO::createShared();
	page->pageIndex = query->pageIndex;
	page->pageSize = query->pageSize;

	DataSelectionDAO dao;
	const uint64_t total = dao.countTrailers(query);
	page->total = v_int64(total);
	page->calcPages();
	if (total == 0 || isBeyondLastPage(total, query))
	{
		return page;
	}

	auto rows = dao.selectTrailersWithPage(query);
	if (rows.empty())
	{
		throw std::runtime_error("Failed to load trailer name list.");
	}

	for (auto& row : rows)
	{
		auto dto = TrailerNameDTO::createShared();
		dto->bracketId = row.getBracketId();
		dto->bracketNo = row.getBracketNo();
		dto->bracketType = row.getType();
		page->addData(dto);
	}
	return page;
}
