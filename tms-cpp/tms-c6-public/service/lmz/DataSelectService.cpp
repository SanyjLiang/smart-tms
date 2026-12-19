#include "stdafx.h"
#include "DataSelectService.h"
#include "dao/lmz/DataSelect/DataSelectDAO.h"

GetShipperNamePageDTO::Wrapper DataSelectService::GetShipperNamePage(long long enterpriseId,
																	const std::string& keywords,
																	uint64_t pageIndex,
																	uint64_t pageSize)
{
	DataSelectDAO dao;

	// The flow requires checking the enterprise before listing its shippers
	if (dao.CountEnterprise(enterpriseId) == 0)
	{
		return nullptr;
	}

	if (pageIndex == 0)
	{
		pageIndex = 1;
	}
	if (pageSize == 0)
	{
		pageSize = 10;
	}

	uint64_t total = dao.CountShipperName(enterpriseId, keywords);
	uint64_t offset = (pageIndex - 1) * pageSize;

	auto rows = oatpp::List<GetShipperNameDTO::Wrapper>::createShared();
	for (auto& row : dao.GetShipperNamePage(enterpriseId, keywords, offset, pageSize))
	{
		auto dto = GetShipperNameDTO::createShared();
		dto->shipperId = row.getShipperId();
		dto->shortName = row.getShortName();
		dto->shipperName = row.getFullName();
		rows->push_back(dto);
	}

	auto page = GetShipperNamePageDTO::createShared();
	page->pageIndex = pageIndex;
	page->pageSize = pageSize;
	page->total = total;
	page->pages = total == 0 ? 0 : (total + pageSize - 1) / pageSize;
	page->rows = rows;
	return page;
}