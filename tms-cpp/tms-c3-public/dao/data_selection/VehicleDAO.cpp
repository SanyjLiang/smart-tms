/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 10:00:00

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
#include "VehicleDAO.h"
#include "VehicleMapper.h"

std::string VehicleDAO::queryConditionBuilder(const VehicleQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
{
	stringstream sqlCondition;
	// 同企业、已审核、未停用、未删除
	sqlCondition << " WHERE t.enterprise_id=? AND t.audit_status=2"
		<< " AND t.disabled_flag=0 AND t.deleted_flag=0";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	// 关键字只匹配车牌号（字段名与 C8 组统一为 vehicleNumber）
	string keyword = query->vehicleNumber.getValue("");
	if (!keyword.empty()) {
		sqlCondition << " AND t.vehicle_number LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + keyword + "%");
	}
	return sqlCondition.str();
}

uint64_t VehicleDAO::count(const VehicleQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	string sql = "SELECT COUNT(*) FROM t_vehicle t";
	sql += queryConditionBuilder(query, enterpriseId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<VehicleDO> VehicleDAO::selectWithPage(const VehicleQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	string sql = "SELECT t.vehicle_id,t.vehicle_number,t.create_time FROM t_vehicle t";
	sql += queryConditionBuilder(query, enterpriseId, params);
	sql += " ORDER BY t.create_time DESC, t.vehicle_id DESC";

	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(10);
	if (pageIndex < 1) pageIndex = 1;
	if (pageSize < 1) pageSize = 10;
	sql += " LIMIT " + std::to_string((pageIndex - 1) * pageSize) + "," + std::to_string(pageSize);

	return sqlSession->executeQuery<VehicleDO>(sql, VehicleMapper(), params);
}

PtrVehicleDO VehicleDAO::selectById(int64_t vehicleId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, vehicleId);
	string sql = "SELECT t.vehicle_id,t.vehicle_number,t.create_time FROM t_vehicle t WHERE t.vehicle_id=?";
	return sqlSession->executeQueryOne<PtrVehicleDO>(sql, PtrVehicleMapper(), params);
}
