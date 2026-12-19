/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/29 21:50:00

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

namespace
{
	// 显式列清单：不使用 SELECT *，只查详情页需要的字段，顺序需与 BracketMapper 的取值一致
	const std::string BRACKET_COLUMNS =
		"bracket_id, enterprise_id, business_mode, bracket_no, manager_id, shorthand_code, "
		"weight, tonnage, type, nature, driving_license_pic, driving_license_attachment, "
		"issuing_organizations, register_time, issue_time, expire_time, "
		"driving_license_ectype_pic, driving_license_ectype_attachment, "
		"audit_status, audit_remark, owner, owner_type, address, vin, plate_color_code, remark, "
		"deleted_flag, create_user_id, create_user_name, create_user_type, create_user_type_desc, "
		"update_user_id, update_user_name, update_time, create_time";
}

PtrBracketDO BracketDAO::selectById(int64_t bracketId, int64_t enterpriseId)
{
	std::string sql = "SELECT " + BRACKET_COLUMNS +
		" FROM t_bracket WHERE bracket_id = ? AND enterprise_id = ? AND deleted_flag = 0";
	// 主键为 bigint，使用 ll（int64）占位符，不做字符串转换
	SqlParams params;
	SQLPARAMS_PUSH(params, "ll", int64_t, bracketId);
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	return sqlSession->executeQueryOne<PtrBracketDO>(sql, PtrBracketMapper(), params);
}

bool BracketDAO::existsBracketNo(int64_t enterpriseId, const std::string& bracketNo, int64_t excludeBracketId)
{
	SqlParams params;
	// 命中 (enterprise_id, bracket_no) 组合索引，COUNT 不需要回表
	std::string sql = "SELECT COUNT(*) FROM t_bracket WHERE deleted_flag = 0 "
		"AND enterprise_id = ? AND bracket_no = ? AND bracket_id <> ?";
	SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
	SQLPARAMS_PUSH(params, "s", std::string, bracketNo);
	SQLPARAMS_PUSH(params, "ll", int64_t, excludeBracketId);
	return sqlSession->executeQueryNumerical(sql, params) > 0;
}
