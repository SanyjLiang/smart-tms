/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 22:05:00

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
#include "DictDAO.h"
#include "DictMapper.h"
#include "SelectionDaoUtil.h"

PtrDictKeyDO DictDAO::selectKeyByCode(const std::string& keyCode)
{
	if (keyCode.empty()) {
		return nullptr;
	}
	const std::string sql =
		"SELECT dict_key_id, key_code, key_name "
		"FROM t_dict_key "
		"WHERE key_code = ? AND deleted_flag = 0 "
		"ORDER BY dict_key_id ASC "
		"LIMIT 1";
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, keyCode);
	return selection_dao_util::executeQueryOneRow<PtrDictKeyDO>(
		sqlSession, sql, DictKeyMapper(), params);
}

std::list<PtrDictValueDO> DictDAO::selectValuesByKeyId(std::uint64_t dictKeyId)
{
	if (dictKeyId == 0ULL) {
		return {};
	}
	const std::string sql =
		"SELECT v.dict_value_id, v.dict_key_id, v.value_code, v.value_name, v.sort "
		"FROM t_dict_key AS k "
		"INNER JOIN t_dict_value AS v ON v.dict_key_id = k.dict_key_id "
		"WHERE k.dict_key_id = ? AND k.deleted_flag = 0 AND v.deleted_flag = 0 "
		"ORDER BY v.sort ASC, v.dict_value_id ASC";
	SqlParams params;
	SQLPARAMS_PUSH(params, "ull", std::uint64_t, dictKeyId);
	return selection_dao_util::executeQueryList<PtrDictValueDO>(
		sqlSession, sql, DictValueMapper(), params);
}

std::list<PtrDictValueDO> DictDAO::selectOptionsByKeyCode(const std::string& keyCode, const std::string& keyword)
{
	if (keyCode.empty()) {
		return {};
	}
	std::string sql =
		"SELECT v.dict_value_id, v.dict_key_id, v.value_code, v.value_name, v.sort "
		"FROM t_dict_key AS k "
		"INNER JOIN t_dict_value AS v ON v.dict_key_id = k.dict_key_id "
		"WHERE k.key_code = ? AND k.deleted_flag = 0 AND v.deleted_flag = 0 ";
	SqlParams params;
	SQLPARAMS_PUSH(params, "s", std::string, keyCode);
	if (!keyword.empty()) {
		const std::string pattern = "%" + selection_dao_util::escapeLikePattern(keyword) + "%";
		sql += "AND v.value_name LIKE ? ESCAPE '!' ";
		SQLPARAMS_PUSH(params, "s", std::string, pattern);
	}
	sql += "ORDER BY v.sort ASC, v.dict_value_id ASC";
	return selection_dao_util::executeQueryList<PtrDictValueDO>(
		sqlSession, sql, DictValueMapper(), params);
}
