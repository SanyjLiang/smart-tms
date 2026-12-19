#include "stdafx.h"
#include "DataSelectionDAO.h"
#include "DataSelectionMapper.h"

void DataSelectionDAO::appendContainsCondition(
	std::ostringstream& sql,
	SqlParams& params,
	const std::string& value,
	const std::string& column)
{
	if (value.empty())
	{
		return;
	}

	sql << " AND " << column << " LIKE CONCAT('%', ?, '%')";
	SQLPARAMS_PUSH(params, "s", std::string, value);
}

std::string DataSelectionDAO::buildDriverCondition(
	const DriverNameQuery::Wrapper& query,
	SqlParams& params)
{
	std::ostringstream sql;
	sql << " WHERE deleted_flag = 0 AND status = 1";

	const std::string driverName = query->driverName
		? query->driverName.getValue("")
		: "";
	appendContainsCondition(
		sql,
		params,
		driverName,
		"driver_name");

	const std::string telephone = query->telephone
		? query->telephone.getValue("")
		: "";
	appendContainsCondition(
		sql,
		params,
		telephone,
		"telephone");

	return sql.str();
}

std::string DataSelectionDAO::buildVehicleCondition(
	const VehicleNameQuery::Wrapper& query,
	SqlParams& params)
{
	std::ostringstream sql;
	sql << " WHERE deleted_flag = 0 AND disabled_flag = 0";

	const std::string vehicleNumber = query->vehicleNumber
		? query->vehicleNumber.getValue("")
		: "";
	appendContainsCondition(
		sql,
		params,
		vehicleNumber,
		"vehicle_number");

	return sql.str();
}

std::string DataSelectionDAO::buildTrailerCondition(
	const TrailerNameQuery::Wrapper& query,
	SqlParams& params)
{
	std::ostringstream sql;
	sql << " WHERE b.deleted_flag = 0"
		<< " AND b.audit_status = 2"
		<< " AND (b.expire_time IS NULL OR b.expire_time >= CURDATE())";

	const std::string bracketNo = query->bracketNo
		? query->bracketNo.getValue("")
		: "";
	appendContainsCondition(
		sql,
		params,
		bracketNo,
		"b.bracket_no");

	if (query->vehicleId)
	{
		sql << " AND ("
			<< "b.bracket_id = ("
			<< "SELECT current_vehicle.bracket_id"
			<< " FROM t_vehicle current_vehicle"
			<< " WHERE current_vehicle.vehicle_id = ?"
			<< " AND current_vehicle.deleted_flag = 0"
			<< " LIMIT 1"
			<< ")"
			<< " OR NOT EXISTS ("
			<< "SELECT 1 FROM t_vehicle used_vehicle"
			<< " WHERE used_vehicle.bracket_id = b.bracket_id"
			<< " AND used_vehicle.deleted_flag = 0"
			<< " AND used_vehicle.disabled_flag = 0"
			<< ")"
			<< ")";
		SQLPARAMS_PUSH(
			params,
			"ll",
			std::int64_t,
			static_cast<std::int64_t>(query->vehicleId.getValue(0)));
	}
	else
	{
		sql << " AND NOT EXISTS ("
			<< "SELECT 1 FROM t_vehicle used_vehicle"
			<< " WHERE used_vehicle.bracket_id = b.bracket_id"
			<< " AND used_vehicle.deleted_flag = 0"
			<< " AND used_vehicle.disabled_flag = 0"
			<< ")";
	}

	return sql.str();
}

uint64_t DataSelectionDAO::countDrivers(
	const DriverNameQuery::Wrapper& query)
{
	SqlParams params;
	const std::string sql =
		"SELECT COUNT(1) FROM t_driver "
		+ buildDriverCondition(query, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<DriverDO> DataSelectionDAO::selectDriversWithPage(
	const DriverNameQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql =
		"SELECT driver_id, driver_name, telephone FROM t_driver ";
	sql += buildDriverCondition(query, params);
	sql += " ORDER BY driver_name ASC, driver_id ASC LIMIT ";

	const uint64_t pageIndex =
		static_cast<uint64_t>(query->pageIndex.getValue(1));
	const uint64_t pageSize =
		static_cast<uint64_t>(query->pageSize.getValue(10));
	sql += std::to_string((pageIndex - 1) * pageSize);
	sql += ",";
	sql += std::to_string(pageSize);

	return sqlSession->executeQuery<DriverDO>(
		sql,
		DriverSelectionMapper(),
		params);
}

uint64_t DataSelectionDAO::countVehicles(
	const VehicleNameQuery::Wrapper& query)
{
	SqlParams params;
	const std::string sql =
		"SELECT COUNT(1) FROM t_vehicle "
		+ buildVehicleCondition(query, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<VehicleDO> DataSelectionDAO::selectVehiclesWithPage(
	const VehicleNameQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql =
		"SELECT vehicle_id, vehicle_number FROM t_vehicle ";
	sql += buildVehicleCondition(query, params);
	sql += " ORDER BY vehicle_number ASC, vehicle_id ASC LIMIT ";

	const uint64_t pageIndex =
		static_cast<uint64_t>(query->pageIndex.getValue(1));
	const uint64_t pageSize =
		static_cast<uint64_t>(query->pageSize.getValue(10));
	sql += std::to_string((pageIndex - 1) * pageSize);
	sql += ",";
	sql += std::to_string(pageSize);

	return sqlSession->executeQuery<VehicleDO>(
		sql,
		VehicleSelectionMapper(),
		params);
}

uint64_t DataSelectionDAO::countTrailers(
	const TrailerNameQuery::Wrapper& query)
{
	SqlParams params;
	const std::string sql =
		"SELECT COUNT(1) FROM t_bracket b "
		+ buildTrailerCondition(query, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<BracketDO> DataSelectionDAO::selectTrailersWithPage(
	const TrailerNameQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql =
		"SELECT b.bracket_id, b.bracket_no, b.type FROM t_bracket b ";
	sql += buildTrailerCondition(query, params);
	sql += " ORDER BY b.bracket_no ASC, b.bracket_id ASC LIMIT ";

	const uint64_t pageIndex =
		static_cast<uint64_t>(query->pageIndex.getValue(1));
	const uint64_t pageSize =
		static_cast<uint64_t>(query->pageSize.getValue(10));
	sql += std::to_string((pageIndex - 1) * pageSize);
	sql += ",";
	sql += std::to_string(pageSize);

	return sqlSession->executeQuery<BracketDO>(
		sql,
		BracketSelectionMapper(),
		params);
}
