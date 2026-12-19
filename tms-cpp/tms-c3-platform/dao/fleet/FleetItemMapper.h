#pragma once
#ifndef _FLEETITEMMAPPER_H_
#define _FLEETITEMMAPPER_H_
#include "Mapper.h"
#include "domain/do/FleetItemDO.h"

/**
 * Result mapper of the fleet item query, columns are read by label.
 */
class FleetItemMapper : public Mapper<PtrFleetItemDO>
{
public:
	PtrFleetItemDO mapper(ResultSet* resultSet) const override
	{
		auto item = std::make_shared<FleetItemDO>();
		item->setFleetItemId(resultSet->getUInt64("fleet_item_id"));
		item->setFleetId(resultSet->getUInt64("fleet_id"));
		item->setItemId(resultSet->getUInt64("item_id"));
		item->setItemType(resultSet->getInt("item_type"));
		item->setCreateUserId(resultSet->getUInt64("create_user_id"));
		item->setCreateUserName(resultSet->getString("create_user_name").asStdString());
		item->setUpdateTime(resultSet->getString("update_time").asStdString());
		item->setCreateTime(resultSet->getString("create_time").asStdString());
		return item;
	}
};

#endif // !_FLEETITEMMAPPER_H_
