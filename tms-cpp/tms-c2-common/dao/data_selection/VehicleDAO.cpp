#include "stdafx.h"
#include "dao/data_selection/VehicleDAO.h"
#include "domain/do/data_selection/VehicleMapper.h"

uint64_t VehicleDAO::count(const VehicleQuery::Wrapper& query, uint64_t enterpriseId)
{
    string sql = "SELECT COUNT(*) FROM t_vehicle WHERE enterprise_id = ? AND deleted_flag = 0 AND disabled_flag = 0 "
        "AND audit_status = 2 AND vehicle_number IS NOT NULL AND vehicle_number <> '' ";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

    string vehicleNumber = query->vehicleNumber.getValue("");
    if (!vehicleNumber.empty())
    {
        sql += "AND vehicle_number LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, vehicleNumber);
    }

    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrVehicleDO> VehicleDAO::selectAll(const VehicleQuery::Wrapper& query, uint64_t enterpriseId)
{
    string sql = "SELECT vehicle_id, vehicle_number, enterprise_id FROM t_vehicle "
        "WHERE enterprise_id = ? AND deleted_flag = 0 AND disabled_flag = 0 "
        "AND audit_status = 2 AND vehicle_number IS NOT NULL AND vehicle_number <> '' ";
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);

    string vehicleNumber = query->vehicleNumber.getValue("");
    if (!vehicleNumber.empty())
    {
        sql += "AND vehicle_number LIKE CONCAT('%',?,'%') ";
        SQLPARAMS_PUSH(params, "s", std::string, vehicleNumber);
    }

    sql += "ORDER BY vehicle_id ";
    sql += "LIMIT ?,?";
    uint64_t pageIndex = query->pageIndex.getValue(1);
    uint64_t pageSize = query->pageSize.getValue(10);
    SQLPARAMS_PUSH(params, "ull", uint64_t, (pageIndex - 1) * pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);

    return sqlSession->executeQuery<PtrVehicleDO>(sql, VehicleMapper(), params);
}
