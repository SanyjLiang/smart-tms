#include "stdafx.h"
#include "FleetItemDAO.h"
#include "DriverListMapper.h"

#include <sstream>

uint64_t FleetItemDAO::selectFleetIdByFleetItemId(uint64_t fleetItemId, uint64_t enterpriseId)
{
	const std::string sql =
		"SELECT fi.fleet_id FROM t_fleet_item fi "
		"INNER JOIN t_fleet f ON f.fleet_id = fi.fleet_id "
		"WHERE fi.fleet_item_id = ? AND fi.item_type = 2 "
		"AND f.enterprise_id = ? AND f.deleted_flag = 0";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, fleetItemId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	return sqlSession->executeQueryNumerical(sql, params);
}

int FleetItemDAO::deleteVehicleByFleetItemId(uint64_t fleetItemId, uint64_t enterpriseId)
{
	const std::string sql =
		"DELETE fi FROM t_fleet_item fi "
		"INNER JOIN t_fleet f ON f.fleet_id = fi.fleet_id "
		"WHERE fi.fleet_item_id = ? AND fi.item_type = 2 "
		"AND f.enterprise_id = ? AND f.deleted_flag = 0";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, fleetItemId);
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	return sqlSession->executeUpdate(sql, params);
}

std::string FleetItemDAO::queryConditionBuilder(const DriverQuery::Wrapper& query, SqlParams& params)
{
	std::stringstream sqlCondition;
	sqlCondition << " WHERE 1=1";
	if (query && query->fleetId)
	{
		sqlCondition << " AND `fleet_id`=?";
		SQLPARAMS_PUSH(params, "ull", uint64_t, query->fleetId.getValue(0));
	}
	return sqlCondition.str();
}

uint64_t FleetItemDAO::countDrivers(const DriverQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql = R"(SELECT COUNT(DISTINCT d.driver_id)
FROM t_fleet_item fi
INNER JOIN t_driver d
ON fi.item_id=d.driver_id
)";
	sql += queryConditionBuilder(query, params);
	sql += " AND fi.item_type = 1";
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrDriverListDO> FleetItemDAO::selectDriverJoinWithPage(const DriverQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql = R"(
SELECT DISTINCT d.driver_id, d.driver_name, d.telephone, d.vehicle_class
FROM t_fleet_item fi
INNER JOIN t_driver d ON fi.item_id = d.driver_id
)";
	sql += queryConditionBuilder(query, params);
	sql += " AND fi.item_type = 1";
	sql += " ORDER BY IFNULL(d.`update_time`, d.`create_time`) DESC, d.`driver_id` DESC ";
	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(10);
	if (pageIndex < 1) pageIndex = 1;
	if (pageSize < 1) pageSize = 10;
	const uint64_t offset = (pageIndex - 1) * pageSize;
	sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(pageSize);

	DriverListMapper mapper;
	return sqlSession->executeQuery<PtrDriverListDO>(sql, mapper, params);
}
