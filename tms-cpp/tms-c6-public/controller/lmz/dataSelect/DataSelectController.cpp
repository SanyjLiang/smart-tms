#include "stdafx.h"
#include "DataSelectController.h"
#include "service/lmz/DataSelectService.h"

GetShipperNamePageJsonVO::Wrapper LmzDataSelectController::execGetShipperNamePage(const GetShipperNameQuery::Wrapper& query)
{
	auto jvo = GetShipperNamePageJsonVO::createShared();

	if (!query || !query->enterpriseId)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	std::string keywords = query->keywords ? query->keywords.getValue("") : "";
	uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
	uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;

	auto page = DataSelectService().GetShipperNamePage(query->enterpriseId.getValue(0),
													  keywords,
													  pageIndex,
													  pageSize);
	// A null page means the enterprise does not exist
	if (!page)
	{
		jvo->init(nullptr, RS_FAIL);
		return jvo;
	}

	jvo->success(page);
	return jvo;
}