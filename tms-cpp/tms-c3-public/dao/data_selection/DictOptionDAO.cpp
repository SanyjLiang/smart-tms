/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/28 04:30:00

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
#include "DictOptionDAO.h"
#include "DictOptionMapper.h"

std::list<DictValueDO> DictOptionDAO::selectByDictKey(const std::string& dictKeyCode, const std::string& keyword)
{
    std::string sql =
        "SELECT v.dict_value_id, v.dict_key_id, v.value_code, v.value_name, v.sort "
        "FROM t_dict_value v "
        "INNER JOIN t_dict_key k ON k.dict_key_id = v.dict_key_id "
        "WHERE k.key_code = ? AND k.deleted_flag = 0 AND v.deleted_flag = 0";
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, dictKeyCode);

    // keyword is optional and matches the dictionary item name fuzzily
    if (!keyword.empty())
    {
        sql += " AND v.value_name LIKE CONCAT('%', ?, '%')";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }
    sql += " ORDER BY v.sort, v.dict_value_id";

    return sqlSession->executeQuery<DictValueDO>(sql, DictOptionMapper(), params);
}
