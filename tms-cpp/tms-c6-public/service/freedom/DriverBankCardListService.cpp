#include "stdafx.h"
#include "DriverBankCardListService.h"
#include "../../dao/freedom/DriverBankCardListDAO.h"

// 从DAO层读取信息并组装成DTO
oatpp::List<DriverBankCardListDTO::Wrapper>
DriverBankCardListService::listByDriverId(const std::string& driverId)
{
	auto result =
		oatpp::List<DriverBankCardListDTO::Wrapper>::createShared();

	DriverBankCardListDAO dao;
	auto cards = dao.selectByDriverId(driverId);

	for (const auto& card : cards)
	{
		auto dto = DriverBankCardListDTO::createShared();

		dto->bank_id = card.getBank_id();
		dto->bank_account = card.getBank_account();
		dto->driver_name = card.getDriver_name();

		result->push_back(dto);
	}

	return result;
}
