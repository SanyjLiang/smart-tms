/*
 Copyright Zero One Star. All rights reserved.
 @Author: c4 team
 @Date: 2026/12/03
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
#include "RegionDAO.h"
#include "AreaMapper.h"

std::list<PtrAreaDO> RegionDAO::selectChildrenByParentCode(const std::string& parentCode, const std::string& areaName)
{
    const std::string sql =
        "SELECT area_code, area_name FROM t_area WHERE parent_code = ? ORDER BY area_code ASC";
    auto connection = sqlSession->getConnection();
    NULL_PTR_CHECK(connection, "Database connection unavailable");
    std::unique_ptr<sql::PreparedStatement> statement(connection->prepareStatement(sql));
    statement->setUInt64(1, std::stoull(parentCode));
    std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    std::list<PtrAreaDO> result;
    AreaMapper mapper;
    while (rows->next())
    {
        result.push_back(mapper.mapper(rows.get()));
    }
    return result;
}
