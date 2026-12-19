/*
 Copyright Zero One Star. All rights reserved.

 @Author: Tanglong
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
#include "BracketDAO.h"

namespace
{
    class BracketMapper : public Mapper<PtrBracketDO>
    {
    public:
        PtrBracketDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<BracketDO>();
            data->setBracketId(rs->getInt64("bracket_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setBracketNo(rs->getString("bracket_no"));
            data->setType(rs->getString("type"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };

    std::string buildCondition(const TrailerNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE enterprise_id=? AND deleted_flag=0";
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->bracketNo && !query->bracketNo->empty())
        {
            condition += " AND bracket_no LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->bracketNo.getValue({}));
        }
        return condition;
    }
}

PtrBracketDO BracketDAO::queryById(int64_t bracketId, int64_t enterpriseId)
{
    const std::string sql = "SELECT bracket_id,enterprise_id,bracket_no,type,deleted_flag FROM t_bracket WHERE bracket_id=? AND enterprise_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrBracketDO>(sql, BracketMapper(), "%ll%ll", bracketId, enterpriseId);
}

uint64_t BracketDAO::countPage(const TrailerNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_bracket" + buildCondition(query, enterpriseId, params), params);
}

std::list<PtrBracketDO> BracketDAO::selectPage(const TrailerNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT bracket_id,enterprise_id,bracket_no,type,deleted_flag FROM t_bracket" + buildCondition(query, enterpriseId, params) + " ORDER BY bracket_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrBracketDO>(sql, BracketMapper(), params);
}
