#pragma once
#ifndef _DRIVER_DAO_
#define _DRIVER_DAO_
#include "BaseDAO.h"
#include "domain/do/FleetItemDO.h"


class DriverDAO : public BaseDAO {
public:
    int deleteByFleetIdAndDriverId(const uint64_t fleetId, const uint64_t driverId)
    {
        std::string sql = "DELETE FROM t_fleet_item "
            "WHERE fleet_id = ? AND item_id = ? AND item_type = 1";
        SqlParams params;
        SQLPARAMS_PUSH(params, "ull", uint64_t, fleetId);
        SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
        return sqlSession->executeUpdate(sql, params);
    }

    bool findFleetDriverId1(const uint64_t driverId) {
        std::string sql = "SELECT COUNT(*) FROM `t_driver` WHERE driver_id = ?";
        SqlParams params;
        SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
        return sqlSession->executeQueryNumerical(sql, params) > 0;
    }

    bool findFleetDriverId2(const uint64_t fleetId, const uint64_t driverId) {
        std::string sql = "SELECT COUNT(*) FROM `t_fleet_item` WHERE fleet_id = ? AND item_id = ? AND item_type = 1";
        SqlParams params;
        SQLPARAMS_PUSH(params, "ull", uint64_t, fleetId);
        SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
        return sqlSession->executeQueryNumerical(sql, params) > 0;
    }
};

#endif // !_DRIVER_DAO_
