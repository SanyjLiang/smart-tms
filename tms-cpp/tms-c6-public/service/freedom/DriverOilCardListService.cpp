#include "stdafx.h"
#include "DriverOilCardListService.h"
#include "../../dao/freedom/DriverOilCardListDAO.h"

oatpp::List<DriverOilCardListDTO::Wrapper>
DriverOilCardListService::listByDriverId(const std::string& driverId)
{
	auto result =
		oatpp::List<DriverOilCardListDTO::Wrapper>::createShared();

	if (driverId.empty())
	{
		return result;
	}

	DriverOilCardListDAO dao;
	auto cards = dao.selectByDriverId(driverId);

	for (const auto& card : cards)
	{
		auto dto = DriverOilCardListDTO::createShared();

		dto->oil_card_id = card.getOil_card_id();
		dto->oil_card_no = card.getOil_card_no();
		dto->oil_card_type = card.getType();
		dto->balance = card.getBalance();

		if (card.getType() == 1)
		{
			dto->oil_card_name =
				ZH_WORDS_GETTER("DRIVEROILCARDLIST.cardtypename.name1");
		}
		else if (card.getType() == 2)
		{
			dto->oil_card_name =
				ZH_WORDS_GETTER("DRIVEROILCARDLIST.cardtypename.name2");
		}
		else
		{
			dto->oil_card_name = "";
		}

		result->push_back(dto);
	}

	return result;
}
