/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/28 14:10:00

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
#include "BracketDAO.h"
#include "BracketMapper.h"

std::string BracketDAO::queryConditionBuilder(const BracketQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
{
	stringstream sqlCondition;
	// 同企业、已审核、未删除（挂车表没有 disabled_flag）
	sqlCondition << " WHERE t.enterprise_id=? AND t.audit_status=2"
		<< " AND t.deleted_flag=0";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

	// 指定车辆时排除已被其他车辆占用的挂车；不传则不按车辆过滤（保持原有下拉范围）
	int64_t vehicleId = query->vehicleId.getValue(0);
	if (vehicleId > 0) {
		sqlCondition << " AND NOT EXISTS (SELECT 1 FROM t_vehicle v"
			<< " WHERE v.bracket_id=t.bracket_id AND v.enterprise_id=t.enterprise_id"
			<< " AND v.deleted_flag=0 AND v.disabled_flag=0 AND v.vehicle_id<>?)";
		SQLPARAMS_PUSH(params, "ll", int64_t, vehicleId);
	}

	// 关键字只匹配挂车号（字段名与 C8 组统一为 bracketNo）
	string keyword = query->bracketNo.getValue("");
	if (!keyword.empty()) {
		sqlCondition << " AND t.bracket_no LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + keyword + "%");
	}
	return sqlCondition.str();
}

uint64_t BracketDAO::count(const BracketQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	string sql = "SELECT COUNT(*) FROM t_bracket t";
	sql += queryConditionBuilder(query, enterpriseId, params);
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<BracketDO> BracketDAO::selectWithPage(const BracketQuery::Wrapper& query, int64_t enterpriseId)
{
	SqlParams params;
	string sql = "SELECT t.bracket_id,t.bracket_no,t.type,t.create_time FROM t_bracket t";
	sql += queryConditionBuilder(query, enterpriseId, params);
	sql += " ORDER BY t.create_time DESC, t.bracket_id DESC";

	uint64_t pageIndex = query->pageIndex.getValue(1);
	uint64_t pageSize = query->pageSize.getValue(10);
	if (pageIndex < 1) pageIndex = 1;
	if (pageSize < 1) pageSize = 10;
	sql += " LIMIT " + std::to_string((pageIndex - 1) * pageSize) + "," + std::to_string(pageSize);

	return sqlSession->executeQuery<BracketDO>(sql, BracketMapper(), params);
}

PtrBracketDO BracketDAO::selectById(int64_t bracketId)
{
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, bracketId);
	string sql = "SELECT t.bracket_id,t.bracket_no,t.type,t.create_time FROM t_bracket t WHERE t.bracket_id=?";
	return sqlSession->executeQueryOne<PtrBracketDO>(sql, PtrBracketMapper(), params);
}
