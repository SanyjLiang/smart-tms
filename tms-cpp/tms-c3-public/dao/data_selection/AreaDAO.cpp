/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/30 23:50:00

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
#include "AreaMapper.h"

std::list<AreaDO> AreaDAO::selectChildren(int parentCode, const std::string& areaName)
{
    // Return the direct children of the given area with the count of their own
    // children, so the frontend knows whether the node is a leaf.
    std::string sql =
        "SELECT a.area_code, a.area_name, "
        "(SELECT COUNT(*) FROM t_area c WHERE c.parent_code = a.area_code) AS sub_count "
        "FROM t_area a "
        "WHERE a.parent_code = ?";
    SqlParams params;
    SQLPARAMS_PUSH(params, "i", int, parentCode);

    // areaName is optional and matches the area name fuzzily
    if (!areaName.empty())
    {
        sql += " AND a.area_name LIKE CONCAT('%', ?, '%')";
        SQLPARAMS_PUSH(params, "s", std::string, areaName);
    }
    sql += " ORDER BY a.area_code";

    return sqlSession->executeQuery<AreaDO>(sql, AreaMapper(), params);
}
