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
#include "FleetDAO.h"

namespace
{
    class FleetMapper : public Mapper<PtrFleetDO>
    {
    public:
        PtrFleetDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<FleetDO>();
            data->setFleetId(rs->getInt64("fleet_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setFleetName(rs->getString("fleet_name"));
            data->setCaptainName(rs->getString("captain_name"));
            data->setAuditStatus(rs->getInt("audit_status"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };

    std::string buildCondition(const FleetNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE deleted_flag=0 AND enterprise_id=?";
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->fleetName && !query->fleetName->empty())
        {
            condition += " AND fleet_name LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->fleetName.getValue({}));
        }
        return condition;
    }
}

PtrFleetDO FleetDAO::queryById(int64_t fleetId, int64_t enterpriseId)
{
    const std::string sql = "SELECT fleet_id,enterprise_id,fleet_name,captain_name,audit_status,deleted_flag FROM t_fleet WHERE fleet_id=? AND enterprise_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrFleetDO>(sql, FleetMapper(), "%ll%ll", fleetId, enterpriseId);
}

uint64_t FleetDAO::countPage(const FleetNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_fleet" + buildCondition(query, enterpriseId, params), params);
}

std::list<PtrFleetDO> FleetDAO::selectPage(const FleetNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT fleet_id,enterprise_id,fleet_name,captain_name,audit_status,deleted_flag FROM t_fleet" + buildCondition(query, enterpriseId, params) + " ORDER BY fleet_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrFleetDO>(sql, FleetMapper(), params);
}
