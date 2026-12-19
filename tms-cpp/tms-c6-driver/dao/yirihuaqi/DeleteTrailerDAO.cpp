/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 15:00:00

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
#include "DeleteTrailerDAO.h"
#include "DeleteTrailerMapper.h"

std::string DeleteTrailerDAO::idsConditionBuilder(const std::list<std::string>& ids, SqlParams& params)
{
	std::stringstream sqlCondition;
	sqlCondition << " AND bracket_id IN (";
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

uint64_t DeleteTrailerDAO::countActiveByIds(const std::list<std::string>& ids, uint64_t enterpriseId)
{
	if (ids.empty())
		return 0;
	// Build the condition and the parameters
	SqlParams params;
	std::string sql = "SELECT COUNT(*) FROM t_bracket WHERE deleted_flag=0 AND enterprise_id=?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	sql += idsConditionBuilder(ids, params);
	// Execute the query
	return sqlSession->executeQueryNumerical(sql, params);
}

PtrBracketDO DeleteTrailerDAO::selectById(const std::string& id)
{
	std::string sql = "SELECT bracket_id,enterprise_id,bracket_no,type,nature,owner,audit_status,deleted_flag,create_time,update_time FROM t_bracket WHERE bracket_id=?";
	return sqlSession->executeQueryOne<PtrBracketDO>(sql, PtrDeleteTrailerMapper(), "%s", id);
}

int DeleteTrailerDAO::softDeleteByIds(const std::list<std::string>& ids, uint64_t enterpriseId,
	uint64_t userId, const std::string& userName)
{
	if (ids.empty())
		return 0;
	// Build the condition and the parameters
	SqlParams params;
	std::string sql = "UPDATE t_bracket SET deleted_flag=1, update_user_id=?, update_user_name=?, update_time=NOW()"
		" WHERE deleted_flag=0 AND enterprise_id=?";
	std::string nameText = userName;
	SQLPARAMS_PUSH(params, "ull", uint64_t, userId);
	SQLPARAMS_PUSH(params, "s", std::string, nameText);
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	sql += idsConditionBuilder(ids, params);
	// Execute the update
	return sqlSession->executeUpdate(sql, params);
}
