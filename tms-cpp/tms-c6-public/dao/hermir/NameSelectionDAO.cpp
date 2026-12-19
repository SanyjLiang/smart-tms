/*
 Copyright Zero One Star. All rights reserved.

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "NameSelectionDAO.h"
#include "NameSelectionMapper.h"
#include "ReadQuery.h"

namespace
{
std::string buildDriverCondition(const DriverNameQuery::Wrapper& query, SqlParams& params)
{
	std::string condition = " WHERE deleted_flag = 0";
	if (query->keyword && !query->keyword->empty())
	{
		condition += " AND (driver_name LIKE ? ESCAPE '!' OR telephone LIKE ? ESCAPE '!')";
		const auto pattern = hermir::buildNamePattern(query->keyword);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	return condition;
}

std::string buildFleetCondition(const FleetNameQuery::Wrapper& query, SqlParams& params)
{
	std::string condition = " WHERE deleted_flag = 0";
	if (query->keyword && !query->keyword->empty())
	{
		condition += " AND (fleet_name LIKE ? ESCAPE '!' OR captain_name LIKE ? ESCAPE '!')";
		const auto pattern = hermir::buildNamePattern(query->keyword);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	return condition;
}
}

std::uint64_t NameSelectionDAO::countDrivers(const DriverNameQuery::Wrapper& query)
{
	SqlParams params;
	const auto sql = "SELECT COUNT(driver_id) AS total FROM t_driver" + buildDriverCondition(query, params);
	hermir::ReadQuery result(sqlSession, sql, params);
	if (!result.get()->next()) throw std::runtime_error("Missing driver count");
	return result.get()->getUInt64("total");
}

std::list<PtrDriverDO> NameSelectionDAO::selectDrivers(const DriverNameQuery::Wrapper& query)
{
	SqlParams params;
	auto sql = "SELECT driver_id, driver_name FROM t_driver" + buildDriverCondition(query, params);
	sql += " ORDER BY driver_id ASC LIMIT ? OFFSET ?";
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, query->pageSize.getValue(10));
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, (query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10));
	hermir::ReadQuery result(sqlSession, sql, params);
	std::list<PtrDriverDO> rows;
	while (result.get()->next()) rows.push_back(DriverNameMapper().mapper(result.get()));
	return rows;
}

std::uint64_t NameSelectionDAO::countFleets(const FleetNameQuery::Wrapper& query)
{
	SqlParams params;
	const auto sql = "SELECT COUNT(fleet_id) AS total FROM t_fleet" + buildFleetCondition(query, params);
	hermir::ReadQuery result(sqlSession, sql, params);
	if (!result.get()->next()) throw std::runtime_error("Missing fleet count");
	return result.get()->getUInt64("total");
}

std::list<PtrFleetDO> NameSelectionDAO::selectFleets(const FleetNameQuery::Wrapper& query)
{
	SqlParams params;
	auto sql = "SELECT fleet_id, fleet_name FROM t_fleet" + buildFleetCondition(query, params);
	sql += " ORDER BY fleet_id ASC LIMIT ? OFFSET ?";
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, query->pageSize.getValue(10));
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, (query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10));
	hermir::ReadQuery result(sqlSession, sql, params);
	std::list<PtrFleetDO> rows;
	while (result.get()->next()) rows.push_back(FleetNameMapper().mapper(result.get()));
	return rows;
}
