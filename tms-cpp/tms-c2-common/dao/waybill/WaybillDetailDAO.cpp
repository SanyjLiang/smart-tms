/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:38:00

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
#include "WaybillDetailDAO.h"
#include "WaybillDetailMapper.h"

#include <string>

PtrWaybillDetailDO WaybillDetailDAO::selectById(uint64_t waybillId, int64_t enterpriseId, bool lock)
{
	// Explicit column list, never use select *
	std::string sql =
		"SELECT w.waybill_id, w.waybill_number, w.waybill_status, "
		"w.route_name, w.lead_seal_number, "
		"d.driver_name, v.vehicle_number "
		"FROM t_waybill w "
		"LEFT JOIN t_driver d ON d.driver_id = w.driver_id AND d.enterprise_id = w.enterprise_id "
		"LEFT JOIN t_vehicle v ON v.vehicle_id = w.vehicle_id AND v.enterprise_id = w.enterprise_id "
		"WHERE w.waybill_id = ? AND w.enterprise_id = ? LIMIT 1";
	if (lock) sql += " FOR UPDATE";

	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", uint64_t, waybillId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	return sqlSession->executeQueryOne<PtrWaybillDetailDO>(
		sql, WaybillDetailMapper(), params);
}

void WaybillDetailDAO::updateLeadSealNumber(uint64_t waybillId, int64_t enterpriseId,
	const std::string& leadSealNumber,
	const std::string& updateTime)
{
	std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(
		"UPDATE t_waybill SET lead_seal_number = ?, update_time = ? "
		"WHERE waybill_id = ? AND enterprise_id = ? AND waybill_status <> 50"));
	stmt->setString(1, leadSealNumber);
	stmt->setString(2, updateTime);
	stmt->setUInt64(3, waybillId);
	stmt->setInt64(4, enterpriseId);
	stmt->executeUpdate();
}
