/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
 @Date: 2026/11/28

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
#include "DictValueDAO.h"

namespace
{
    class DictValueMapper : public Mapper<PtrDictValueDO>
    {
    public:
        PtrDictValueDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DictValueDO>();
            data->setDictValueId(rs->getInt64("dict_value_id"));
            data->setDictKeyId(rs->getInt64("dict_key_id"));
            data->setValueName(rs->getString("value_name"));
            data->setValueCode(rs->getString("value_code"));
            data->setSort(rs->getInt("sort"));
            data->setDeletedFlag(rs->getInt("deleted_flag"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

PtrDictValueDO DictValueDAO::queryById(int64_t dictValueId)
{
    const std::string sql = "SELECT dict_value_id,dict_key_id,value_name,value_code,sort,deleted_flag,create_time,update_time "
                            "FROM t_dict_value WHERE dict_value_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrDictValueDO>(sql, DictValueMapper(), "%ll", dictValueId);
}

std::list<PtrDictValueDO> DictValueDAO::queryByKeyId(int64_t dictKeyId)
{
    const std::string sql = "SELECT dict_value_id,dict_key_id,value_name,value_code,sort,deleted_flag,create_time,update_time "
                            "FROM t_dict_value WHERE dict_key_id=? AND deleted_flag=0 ORDER BY sort,dict_value_id";
    return sqlSession->executeQuery<PtrDictValueDO>(sql, DictValueMapper(), "%ll", dictKeyId);
}

std::list<PtrDictValueDO> DictValueDAO::queryByKeyCode(const std::string& keyCode, const std::string& keyword)
{
    std::string sql = "SELECT v.dict_value_id,v.dict_key_id,v.value_name,v.value_code,v.sort,v.deleted_flag,v.create_time,v.update_time "
                      "FROM t_dict_value v INNER JOIN t_dict_key k ON k.dict_key_id=v.dict_key_id "
                      "WHERE v.deleted_flag=0 AND k.deleted_flag=0 AND k.key_code=?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, keyCode);
    if (!keyword.empty())
    {
        sql += " AND v.value_name LIKE CONCAT('%',?,'%')";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }
    sql += " ORDER BY v.sort,v.dict_value_id";
    return sqlSession->executeQuery<PtrDictValueDO>(sql, DictValueMapper(), params);
}

std::list<PtrDictValueDO> DictValueDAO::queryAllValues(const std::string& keyword)
{
    std::string sql = "SELECT dict_value_id,dict_key_id,value_name,value_code,sort,deleted_flag,create_time,update_time "
                      "FROM t_dict_value WHERE deleted_flag=0";
    SqlParams params;
    if (!keyword.empty())
    {
        sql += " AND value_name LIKE CONCAT('%',?,'%')";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }
    sql += " ORDER BY dict_key_id,sort,dict_value_id";
    return sqlSession->executeQuery<PtrDictValueDO>(sql, DictValueMapper(), params);
}
