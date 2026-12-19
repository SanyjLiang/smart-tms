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
#include "ShipperDAO.h"

namespace
{
    class ShipperMapper : public Mapper<PtrShipperDO>
    {
    public:
        PtrShipperDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<ShipperDO>();
            data->setShipperId(rs->getInt64("shipper_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setConsignor(rs->getString("consignor"));
            data->setDisableFlag(rs->getInt("disable_flag"));
            data->setDeletedFlag(rs->getInt("deleted_flag"));
            return data;
        }
    };

    std::string buildCondition(const ShipperNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE enterprise_id=? AND deleted_flag=0 AND disable_flag=0";
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->consignor && !query->consignor->empty())
        {
            condition += " AND consignor LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->consignor.getValue({}));
        }
        return condition;
    }
}

PtrShipperDO ShipperDAO::queryById(int64_t shipperId, int64_t enterpriseId)
{
    const std::string sql = "SELECT shipper_id,enterprise_id,consignor,disable_flag,deleted_flag FROM t_shipper WHERE shipper_id=? AND enterprise_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrShipperDO>(sql, ShipperMapper(), "%ll%ll", shipperId, enterpriseId);
}

uint64_t ShipperDAO::countPage(const ShipperNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_shipper" + buildCondition(query, enterpriseId, params), params);
}

std::list<PtrShipperDO> ShipperDAO::selectPage(const ShipperNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT shipper_id,enterprise_id,consignor,disable_flag,deleted_flag FROM t_shipper" + buildCondition(query, enterpriseId, params) + " ORDER BY shipper_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrShipperDO>(sql, ShipperMapper(), params);
}
