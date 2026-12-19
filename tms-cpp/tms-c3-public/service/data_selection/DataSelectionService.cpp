#include "stdafx.h"
#include <cstdint>
#include <string>
#include "DataSelectionService.h"
#include "dao/data_selection/FleetDAO.h"
#include "dao/data_selection/ShipperDAO.h"
#include "dao/data_selection/DriverDAO.h"
#include "dao/data_selection/CarCostCategoryDAO.h"

// Upper bound of one page to keep the query bounded.
static const uint64_t MAX_PAGE_SIZE = 100;
// Fallback page size when the request provides an invalid value.
static const uint64_t DEFAULT_PAGE_SIZE = 20;

FleetNamePageDTO::Wrapper DataSelectionService::listFleetNames(
	const FleetNameQuery::Wrapper& query, int64_t enterpriseId)
{
	FleetNamePageDTO::Wrapper page = FleetNamePageDTO::createShared();

	// Validate and normalize pagination parameters.
	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(DEFAULT_PAGE_SIZE);
	if (pageIndex < 1)
		pageIndex = 1;
	if (pageSize < 1)
		pageSize = DEFAULT_PAGE_SIZE;
	if (pageSize > MAX_PAGE_SIZE)
		pageSize = MAX_PAGE_SIZE;
	page->pageIndex = pageIndex;
	page->pageSize = pageSize;

	FleetDAO fleetDAO;
	const uint64_t total = fleetDAO.count(query, enterpriseId);
	if (total == 0)
		return page;

	page->total = total;
	page->calcPages();

	// Pages beyond the result set should return an empty row list.
	if (pageIndex > static_cast<uint64_t>(page->pages.getValue(0)))
		return page;

	const uint64_t offset = (pageIndex - 1) * pageSize;
	std::list<PtrFleetDO> fleets = fleetDAO.selectWithPage(query, enterpriseId, offset, pageSize);
	for (PtrFleetDO& one : fleets)
	{
		FleetNameDTO::Wrapper dto = FleetNameDTO::createShared();
		dto->fleetId = one->getFleetId();
		dto->fleetName = one->getFleetName();
		dto->captainName = one->getCaptainName();
		page->addData(dto);
	}
	return page;
}

ShipperPageVO::Wrapper
DataSelectionService::listShipperNames(
	const ShipperNameQuery::Wrapper& query,
	int64_t enterpriseId)
{
	ShipperPageVO::Wrapper page = ShipperPageVO::createShared();

	// Validate and normalize pagination parameters.
	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(DEFAULT_PAGE_SIZE);
	if (pageIndex < 1)
		pageIndex = 1;
	if (pageSize < 1)
		pageSize = DEFAULT_PAGE_SIZE;
	if (pageSize > MAX_PAGE_SIZE)
		pageSize = MAX_PAGE_SIZE;
	page->pageIndex = pageIndex, page->pageSize = pageSize;

	ShipperDAO dao;
	const uint64_t total = dao.count(query, enterpriseId);
	if (total == 0)
		return page;

	page->total = total;
	page->calcPages();

	// Pages beyond the result set should return an empty row list.
	if (pageIndex > static_cast<uint64_t>(page->pages.getValue(0)))
		return page;

	const uint64_t offset = (pageIndex - 1) * pageSize;
	std::list<PtrShipperDO> shippers = dao.selectWithPage(query, enterpriseId, offset, pageSize);
	for (PtrShipperDO& one : shippers)
	{
		ShipperVO::Wrapper dto = ShipperVO::createShared();
		dto->shipperId = one->getShipperId();
		dto->consignor = one->getConsignor();
		page->addData(dto);
	}
	return page;
}

DriverPageVO::Wrapper
DataSelectionService::listDriverNames(
	const DriverNameQuery::Wrapper& query,
	int64_t enterpriseId)
{
	DriverPageVO::Wrapper page = DriverPageVO::createShared();

	// Validate and normalize pagination parameters.
	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(DEFAULT_PAGE_SIZE);
	if (pageIndex < 1)
		pageIndex = 1;
	if (pageSize < 1)
		pageSize = DEFAULT_PAGE_SIZE;
	if (pageSize > MAX_PAGE_SIZE)
		pageSize = MAX_PAGE_SIZE;
	page->pageIndex = pageIndex, page->pageSize = pageSize;

	DriverDAO dao;
	const uint64_t total = dao.count(query, enterpriseId);
	if (total == 0)
		return page;

	page->total = total;
	page->calcPages();

	// Pages beyond the result set should return an empty row list.
	if (pageIndex > static_cast<uint64_t>(page->pages.getValue(0)))
		return page;

	const uint64_t offset = (pageIndex - 1) * pageSize;
	std::list<PtrDriverDO> drivers = dao.selectWithPage(query, enterpriseId, offset, pageSize);
	for (PtrDriverDO& one : drivers)
	{
		DriverVO::Wrapper dto = DriverVO::createShared();
		dto->driverId = one->getDriverId();
		dto->driverName = one->getDriverName();
		dto->telephone = one->getTelephone();
		page->addData(dto);
	}
	return page;
}


oatpp::List<CarCostCategoryDTO::Wrapper>
DataSelectionService::listCarCostCategories(
	const InTransitCostCategoryQuery::Wrapper& query)
{
	oatpp::List<CarCostCategoryDTO::Wrapper> rows = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();

	CarCostCategoryDAO dao;
	std::list<PtrCarCostCategoryDO> categories = dao.selectByCondition(query);
	for (PtrCarCostCategoryDO& one : categories)
	{
		CarCostCategoryDTO::Wrapper dto = CarCostCategoryDTO::createShared();
		dto->categoryId = one->getCategoryId();
		dto->costType = one->getCostType();
		dto->categoryName = one->getCategoryName();
		dto->payMode = one->getPayMode();
		dto->sort = one->getSort();
		rows->push_back(dto);
	}
	return rows;
}
