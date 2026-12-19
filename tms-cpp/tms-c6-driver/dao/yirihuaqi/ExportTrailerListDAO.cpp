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
#include "ExportTrailerListDAO.h"
#include "ExportTrailerListMapper.h"

std::string ExportTrailerListDAO::queryConditionBuilder(const ExportTrailerListQuery::Wrapper& query, SqlParams& params)
{
	std::stringstream sqlCondition;
	// Trailer number, fuzzy match
	std::string bracketNo = query->bracketNo ? query->bracketNo.getValue("") : "";
	if (!bracketNo.empty())
	{
		sqlCondition << " AND bracket_no LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + bracketNo + "%");
	}
	// Owner, fuzzy match
	std::string owner = query->owner ? query->owner.getValue("") : "";
	if (!owner.empty())
	{
		sqlCondition << " AND owner LIKE ?";
		SQLPARAMS_PUSH(params, "s", std::string, "%" + owner + "%");
	}
	// Audit status, exact match
	if (query->auditStatus)
	{
		sqlCondition << " AND audit_status = ?";
		SQLPARAMS_PUSH(params, "i", int32_t, query->auditStatus.getValue(0));
	}
	return sqlCondition.str();
}

std::list<PtrBracketDO> ExportTrailerListDAO::selectByCondition(const ExportTrailerListQuery::Wrapper& query, uint64_t enterpriseId)
{
	// Build the condition and the parameters
	SqlParams params;
	std::string sql = "SELECT bracket_id,bracket_no,type,nature,weight,tonnage,owner,audit_status,create_time"
		" FROM t_bracket WHERE deleted_flag=0 AND enterprise_id=?";
	SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
	sql += queryConditionBuilder(query, params);
	sql += " ORDER BY create_time DESC";
	// Execute the query
	return sqlSession->executeQuery<PtrBracketDO>(sql, PtrExportTrailerListMapper(), params);
}
