#include "stdafx.h"
#include "DriverBankService.h"
#include "dao/driver/DriverBankDAO.h"

oatpp::List<DriverBankDTO::Wrapper> DriverBankService::listByDriverId(const DriverBankQuery::Wrapper& query)
{
	auto list = oatpp::List<DriverBankDTO::Wrapper>::createShared();

	// 没传 driverId 直接返回空列表
	if (!query->driverId) return list;
	int64_t driverId = query->driverId.getValue(0);
	if (driverId <= 0) return list;

	DriverBankDAO dao;
	std::list<DriverBankDO> rows = dao.selectByDriverId(driverId);
	for (DriverBankDO& sub : rows)
	{
		auto dto = DriverBankDTO::createShared();
		dto->bankId = sub.getBankIdPtr() ? std::stoll(sub.getBankId()) : 0;
		dto->bankName = sub.getBankName();
		list->push_back(dto);
	}
	return list;
}