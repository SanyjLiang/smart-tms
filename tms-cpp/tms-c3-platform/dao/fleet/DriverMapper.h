#pragma once
#ifndef _DRIVER_MAPPER_
#define _DRIVER_MAPPER_

#include "Mapper.h"
#include "domain/do/FleetItemDO.h"

/**
 * Result mapper of the fleet item query.
 */
class PtrSampleMapper : public Mapper<PtrFleetItemDO>
{
public:
	PtrFleetItemDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FleetItemDO>();
		data->setFleetItemId(resultSet->getUInt64(1));
		data->setFleetId(resultSet->getUInt64(2));
		data->setItemId(resultSet->getUInt64(3));
		data->setItemType(resultSet->getInt(4));
		data->setCreateUserId(resultSet->getUInt64(5));
		data->setCreateUserName(resultSet->getString(6).asStdString());
		return data;
	}
};

#endif // !_DRIVER_MAPPER_
