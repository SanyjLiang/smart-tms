/*
 Copyright Zero One Star. All rights reserved.

 @Author: T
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
#include "AreaDAO.h"

namespace
{
    class AreaMapper : public Mapper<PtrAreaDO>
    {
    public:
        PtrAreaDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<AreaDO>();
            data->setAreaCode(rs->getUInt("area_code"));
            data->setParentCode(rs->getUInt("parent_code"));
            data->setAreaName(rs->getString("area_name"));
            data->setFullName(rs->getString("full_name"));
            data->setDepth(rs->getInt("depth"));
            data->setSubCount(rs->getInt("sub_count"));
            data->setUpdateTime(rs->getString("update_time"));
            data->setCreateTime(rs->getString("create_time"));
            return data;
        }
    };
}

std::list<PtrAreaDO> AreaDAO::queryByParentCode(uint32_t parentCode, const std::string& areaName)
{
    std::string sql = "SELECT a.area_code,a.parent_code,a.area_name,a.full_name,a.depth,a.update_time,a.create_time,"
                      "(SELECT COUNT(*) FROM t_area c WHERE c.parent_code=a.area_code) AS sub_count "
                      "FROM t_area a WHERE a.parent_code=?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ui", uint32_t, parentCode);
    if (!areaName.empty())
    {
        sql += " AND a.area_name LIKE CONCAT('%',?,'%')";
        SQLPARAMS_PUSH(params, "s", std::string, areaName);
    }
    sql += " ORDER BY a.area_code";
    return sqlSession->executeQuery<PtrAreaDO>(sql, AreaMapper(), params);
}
