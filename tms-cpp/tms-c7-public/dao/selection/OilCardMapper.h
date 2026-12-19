#pragma once
#ifndef _OIL_CARD_MAPPER_
#define _OIL_CARD_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/OilCardDO.h"

class OilCardMapper : public Mapper<PtrOilCardDO>
{
public:
	PtrOilCardDO mapper(ResultSet* resultSet) const override
	{
		PtrOilCardDO data = std::make_shared<OilCardDO>();
		data->setOilCardId(resultSet->getUInt64("oil_card_id"));
		if (!resultSet->isNull("oil_card_no"))
			data->setOilCardNo(resultSet->getString("oil_card_no"));
		return data;
	}
};

#endif
