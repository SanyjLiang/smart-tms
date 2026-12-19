#include "stdafx.h"
#include "dao/data_selection/ShipperDAO.h"
#include "domain/do/data_selection/ShipperMapper.h"

uint64_t ShipperDAO::count(const ShipperQuery::Wrapper& query, uint64_t enterpriseId)
{
    string sql = "SELECT COUNT(*) FROM t_shipper WHERE enterprise_id = ? AND deleted_flag = 0 AND disable_flag = 0 ";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

    string consignor = query->consignor.getValue("");
    if (!consignor.empty())
    {
        sql += "AND consignor LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, consignor);
    }

    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrShipperDO> ShipperDAO::selectAll(const ShipperQuery::Wrapper& query, uint64_t enterpriseId)
{
    string sql = "SELECT shipper_id, consignor, enterprise_id FROM t_shipper "
        "WHERE enterprise_id = ? AND deleted_flag = 0 AND disable_flag = 0 ";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

    string consignor = query->consignor.getValue("");
    if (!consignor.empty())
    {
        sql += "AND consignor LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, consignor);
    }

    sql += "ORDER BY shipper_id ";
    sql += "LIMIT ?,?";
    uint64_t pageIndex = query->pageIndex.getValue(1);
    uint64_t pageSize = query->pageSize.getValue(10);
    SQLPARAMS_PUSH(params, "ull", uint64_t, (pageIndex - 1) * pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);

    return sqlSession->executeQuery<PtrShipperDO>(sql, ShipperMapper(), params);
}
