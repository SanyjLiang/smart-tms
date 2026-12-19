#include "stdafx.h"
#include "OilCardNameService.h"
#include "dao/selection/OilCardDAO.h"

oatpp::List<OilCardNameDTO::Wrapper> OilCardNameService::queryOilCardNames(
	const OilCardNameQuery::Wrapper& query)
{
	auto result = oatpp::List<OilCardNameDTO::Wrapper>::createShared();

	OilCardDAO dao;
	for (const auto& row : dao.selectByNameList(query))
	{
		auto dto = OilCardNameDTO::createShared();
		dto->oilCardId = row->getOilCardId();
		dto->oilCardNo = oatpp::String(row->getOilCardNo());
		result->push_back(dto);
	}
	return result;
}
