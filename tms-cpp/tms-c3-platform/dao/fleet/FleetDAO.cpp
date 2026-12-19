/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/11/26 13:58:00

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
#include "FleetDAO.h"
#include "FleetMapper.h"
#include "FleetBankMapper.h"
#include "Mapper.h"

#include <sstream>

std::string FleetDAO::queryConditionBuilder(const FleetQuery::Wrapper& query, SqlParams& params)
{
	std::stringstream sqlCondition;
	// Only query records that have not been deleted
	sqlCondition << " WHERE deleted_flag = 0";

	// Fuzzy match on fleet name, captain name and captain phone
	if (query->keywords && !query->keywords->empty())
	{
		const std::string keyword = "%" + query->keywords.getValue("") + "%";
		sqlCondition << " AND (fleet_name LIKE ? OR captain_name LIKE ? OR captain_phone LIKE ?)";
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
		SQLPARAMS_PUSH(params, "s", std::string, keyword);
	}

	// Filter by audit status
	if (query->auditStatus)
	{
		sqlCondition << " AND audit_status=?";
		SQLPARAMS_PUSH(params, "i", int32_t, query->auditStatus.getValue(0));
	}

	// Filter by create time range in the form YYYY-MM-DD,YYYY-MM-DD
	if (query->createTime && !query->createTime->empty())
	{
		const std::string range = query->createTime.getValue("");
		const auto pos = range.find(',');
		if (pos != std::string::npos)
		{
			const std::string startDate = range.substr(0, pos);
			const std::string endDate = range.substr(pos + 1);
			sqlCondition << " AND create_time >= ?"
				<< " AND create_time < DATE_ADD(?, INTERVAL 1 DAY)";
			SQLPARAMS_PUSH(params, "s", std::string, startDate);
			SQLPARAMS_PUSH(params, "s", std::string, endDate);
		}
	}
	return sqlCondition.str();
}

uint64_t FleetDAO::count(const FleetQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql = "SELECT COUNT(*) FROM t_fleet";
	sql += queryConditionBuilder(query, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrFleetDO> FleetDAO::selectWithPage(const FleetQuery::Wrapper& query)
{
	SqlParams params;
	std::string sql =
		"SELECT fleet_id, fleet_name, captain_name, captain_phone, audit_status "
		"FROM t_fleet";
	sql += queryConditionBuilder(query, params);
	// Newest fleets first, break ties by fleet id
	sql += " ORDER BY update_time DESC, fleet_id DESC";
	// Paging, pageIndex starts from 1
	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(10);
	if (pageIndex < 1) pageIndex = 1;
	if (pageSize < 1) pageSize = 10;
	const uint64_t offset = (pageIndex - 1) * pageSize;
	sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(pageSize);

	return sqlSession->executeQuery<PtrFleetDO>(sql, FleetListMapper(), params);
}

int FleetDAO::deleteFleet(const FleetDO& data)
{
	std::ostringstream where;
	where << data.getPrimaryField()->getColumn() << " = " << data.getFleetId()
		<< " AND deleted_flag = 0 AND enterprise_id = " << data.getEnterpriseId();
	return update(data, where.str());
}

int FleetDAO::auditFleet(const FleetDO& data)
{
	std::ostringstream where;
	where << data.getPrimaryField()->getColumn() << " = " << data.getFleetId()
		<< " AND enterprise_id = " << data.getEnterpriseId()<<" AND audit_status = 1";
	return update(data, where.str());
}

std::list<PtrVehicleDO> FleetDAO::listAllFleetVehicle(const uint64_t& fleetId, const uint64_t& enterpriseId)
{

	string sql = R"(
			SELECT 
				vehicle_number,
				vehicle_type
			FROM
				t_vehicle AS vehicle
			JOIN
			(
				SELECT
					item_id,
					fleet.enterprise_id AS enterprise_id
				FROM
					t_fleet_item AS fleet_item
				JOIN
					t_fleet AS fleet
				ON
					fleet_item.fleet_id = fleet.fleet_id
				WHERE
					item_type = 2 AND
					fleet.fleet_id = ? AND
					fleet.enterprise_id = ? AND
					fleet.deleted_flag = 0
			) AS f
			ON
				vehicle.vehicle_id = f.item_id AND
				vehicle.enterprise_id = f.enterprise_id
			WHERE
				vehicle.audit_status = 2 AND
				vehicle.deleted_flag = 0)";
	// 执行查询
	return sqlSession->executeQuery<PtrVehicleDO>(sql, PtrFleetVehicleMapper(), "%ull%ull", fleetId, enterpriseId);
}

PtrFleetDO FleetDAO::selectById(uint64_t fleetId)
{
	std::string sql =
		"SELECT fleet_id, manager_id, fleet_name, captain_name, captain_phone, "
		"captain_id_card, shorthand_code, remark, create_user_name, create_time, "
		"captain_id_card_front_pic, captain_id_card_back_pic "
		"FROM t_fleet "
		"WHERE fleet_id = ? AND deleted_flag = 0";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, fleetId);
	return sqlSession->executeQueryOne<PtrFleetDO>(sql, FleetMapper(), params);
}

std::list<PtrFleetBankDO> FleetDAO::selectBanksByFleetId(uint64_t fleetId)
{
	std::string sql =
		"SELECT bank_id, fleet_id, bank_type, bank_name, bank_branch_name, "
		"account_name, bank_account, attachment, default_flag, deleted_flag, "
		"update_time, create_time "
		"FROM t_fleet_bank "
		"WHERE fleet_id = ? AND deleted_flag = 0";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, fleetId);
	return sqlSession->executeQuery<PtrFleetBankDO>(sql, FleetBankMapper(), params);
}
