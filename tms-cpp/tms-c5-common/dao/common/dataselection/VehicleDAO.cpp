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
#include "VehicleDAO.h"

namespace
{
    class VehicleMapper : public Mapper<PtrVehicleDO>
    {
    public:
        PtrVehicleDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<VehicleDO>();
            data->setVehicleId(rs->getInt64("vehicle_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setVehicleNumber(rs->getString("vehicle_number"));
            data->setDisabledFlag(rs->getInt("disabled_flag"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };

    std::string buildCondition(const VehicleNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE enterprise_id=? AND disabled_flag=0 AND deleted_flag=0";
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->vehicleNumber && !query->vehicleNumber->empty())
        {
            condition += " AND vehicle_number LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->vehicleNumber.getValue({}));
        }
        return condition;
    }
}

PtrVehicleDO VehicleDAO::queryById(int64_t vehicleId, int64_t enterpriseId)
{
    const std::string sql = "SELECT vehicle_id,enterprise_id,vehicle_number,disabled_flag,deleted_flag FROM t_vehicle WHERE vehicle_id=? AND enterprise_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrVehicleDO>(sql, VehicleMapper(), "%ll%ll", vehicleId, enterpriseId);
}

uint64_t VehicleDAO::countPage(const VehicleNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_vehicle" + buildCondition(query, enterpriseId, params), params);
}

std::list<PtrVehicleDO> VehicleDAO::selectPage(const VehicleNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT vehicle_id,enterprise_id,vehicle_number,disabled_flag,deleted_flag FROM t_vehicle" + buildCondition(query, enterpriseId, params) + " ORDER BY vehicle_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrVehicleDO>(sql, VehicleMapper(), params);
}
