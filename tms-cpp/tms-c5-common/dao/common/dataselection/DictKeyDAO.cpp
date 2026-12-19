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
#include "DictKeyDAO.h"

namespace
{
    class DictKeyMapper : public Mapper<PtrDictKeyDO>
    {
    public:
        PtrDictKeyDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DictKeyDO>();
            data->setDictKeyId(rs->getInt64("dict_key_id"));
            data->setKeyCode(rs->getString("key_code"));
            data->setKeyName(rs->getString("key_name"));
            data->setRemark(rs->getString("remark"));
            data->setDeletedFlag(rs->getInt("deleted_flag"));
            data->setUpdateTime(rs->getString("update_time"));
            data->setCreateTime(rs->getString("create_time"));
            return data;
        }
    };
}

std::list<PtrDictKeyDO> DictKeyDAO::queryAll()
{
    const std::string sql = "SELECT dict_key_id,key_code,key_name,remark,deleted_flag,update_time,create_time "
                            "FROM t_dict_key WHERE deleted_flag=0 ORDER BY dict_key_id";
    return sqlSession->executeQuery<PtrDictKeyDO>(sql, DictKeyMapper());
}
