#pragma once

#ifndef _FLEETITEM_DO_
#define _FLEETITEM_DO_

#include "DoInclude.h"
#include <cstdint>

class FleetItemDO : public BaseDO {
    MYSQL_SYNTHESIZE(uint64_t, fleetItemId, FleetItemId);
    MYSQL_SYNTHESIZE(uint64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(uint64_t, itemId, ItemId);
    MYSQL_SYNTHESIZE(int32_t, itemType, ItemType);
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    FleetItemDO() : BaseDO("t_fleet_item") {
        MYSQL_ADD_FIELD_PK("fleet_item_id", "ull", fleetItemId);
        MYSQL_ADD_FIELD("fleet_id", "ull", fleetId);
        MYSQL_ADD_FIELD("item_id", "ull", itemId);
        MYSQL_ADD_FIELD("item_type", "i", itemType);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<FleetItemDO> PtrFleetItemDO;

#endif // !_FLEETITEM_DO_
