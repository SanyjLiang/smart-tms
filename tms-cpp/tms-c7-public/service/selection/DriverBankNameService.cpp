#include "stdafx.h"
#include "DriverBankNameService.h"
#include "dao/selection/DriverBankDAO.h"

oatpp::List<DriverBankNameDTO::Wrapper> DriverBankNameService::queryDriverBankNames(
	const DriverBankNameQuery::Wrapper& query)
{
	auto result = oatpp::List<DriverBankNameDTO::Wrapper>::createShared();

	DriverBankDAO dao;
	for (const auto& row : dao.selectByNameList(query))
	{
		auto dto = DriverBankNameDTO::createShared();
		dto->bankId = row->getBankId();
		dto->bankName = oatpp::String(row->getBankName());
		result->push_back(dto);
	}
	return result;
}
