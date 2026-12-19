#pragma once

#ifndef _DRIVER_BANK_MAPPER_
#define _DRIVER_BANK_MAPPER_

#include "Mapper.h"
#include "domain/do/selection/DriverBankDO.h"


class DriverBankMapper : public Mapper<PtrDriverBankDO>
{
public:
	PtrDriverBankDO mapper(ResultSet* resultSet) const override
	{
		PtrDriverBankDO data = std::make_shared<DriverBankDO>();
		data->setBankId(resultSet->getUInt64("bank_id"));
		if (!resultSet->isNull("bank_name"))
			data->setBankName(resultSet->getString("bank_name"));
		return data;
	}
};

#endif 
