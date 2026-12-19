#include "stdafx.h"
#include "dao/data_selection/DriverDAO.h"
#include "domain/do/data_selection/DriverMapper.h"

uint64_t DriverDAO::count(const DriverQuery::Wrapper& query, uint64_t enterpriseId)
{
    string sql = "SELECT COUNT(*) FROM t_driver WHERE enterprise_id = ? AND deleted_flag = 0 ";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

    string driverName = query->driverName.getValue("");
    if (!driverName.empty())
    {
        sql += "AND driver_name LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, driverName);
    }

    string telephone = query->telephone.getValue("");
    if (!telephone.empty())
    {
        sql += "AND telephone LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, telephone);
    }

    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrDriverDO> DriverDAO::selectAll(const DriverQuery::Wrapper& query, uint64_t enterpriseId)
{
    string sql = "SELECT driver_id, driver_name, telephone, enterprise_id FROM t_driver "
                 "WHERE enterprise_id = ? AND deleted_flag = 0 ";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

    string driverName = query->driverName.getValue("");
    if (!driverName.empty())
    {
        sql += "AND driver_name LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, driverName);
    }

    string telephone = query->telephone.getValue("");
    if (!telephone.empty())
    {
        sql += "AND telephone LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, telephone);
    }

    sql += "ORDER BY driver_id ";
    sql += "LIMIT ?,?";
    uint64_t pageIndex = query->pageIndex.getValue(1);
    uint64_t pageSize = query->pageSize.getValue(10);
    SQLPARAMS_PUSH(params, "ull", uint64_t, (pageIndex - 1) * pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);

    return sqlSession->executeQuery<PtrDriverDO>(sql, DriverMapper(), params);
}
