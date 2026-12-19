/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 13:36:00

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
#include <sstream>
#include "DeleteVehicleDAO.h"
#include "DeleteVehicleMapper.h"

std::string DeleteVehicleDAO::idsConditionBuilder(const std::list<std::string>& ids, SqlParams& params)
{
	std::stringstream sqlCondition;
	sqlCondition << " AND `vehicle_id` IN (";
	bool isFirst = true;
	for (const auto& id : ids)
	{
		if (!isFirst)
			sqlCondition << ",";
		sqlCondition << "?";
		SQLPARAMS_PUSH(params, "s", std::string, id);
		isFirst = false;
	}
	sqlCondition << ")";
	return sqlCondition.str();
}

uint64_t DeleteVehicleDAO::countActiveByIds(const std::list<std::string>& ids, uint64_t enterpriseId)
{
	if (ids.empty())
		return 0;
	// Build the condition and the parameters
	SqlParams params;
	std::string sql = "SELECT COUNT(*) FROM t_vehicle WHERE `deleted_flag`=0 AND `enterprise_id`=?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	sql += idsConditionBuilder(ids, params);
	// Execute the query
	return sqlSession->executeQueryNumerical(sql, params);
}

PtrDeleteVehicleDO DeleteVehicleDAO::selectById(const std::string& id)
{
	std::string sql = "SELECT vehicle_id,enterprise_id,vehicle_number,vehicle_type,owner,audit_status,disabled_flag,deleted_flag,create_time,update_time FROM t_vehicle WHERE `vehicle_id`=?";
	return sqlSession->executeQueryOne<PtrDeleteVehicleDO>(sql, PtrDeleteVehicleMapper(), "%s", id);
}

int DeleteVehicleDAO::softDeleteByIds(const std::list<std::string>& ids, uint64_t enterpriseId,
	uint64_t userId, const std::string& userName)
{
	if (ids.empty())
		return 0;
	// Build the condition and the parameters
	SqlParams params;
	std::string sql = "UPDATE t_vehicle SET `deleted_flag`=1, `update_user_id`=?, `update_user_name`=?, `update_time`=NOW()"
		" WHERE `deleted_flag`=0 AND `enterprise_id`=?";
	std::string nameText = userName;
	SQLPARAMS_PUSH(params, "ull", uint64_t, userId);
	SQLPARAMS_PUSH(params, "s", std::string, nameText);
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	sql += idsConditionBuilder(ids, params);
	// Execute the update
	return sqlSession->executeUpdate(sql, params);
}
