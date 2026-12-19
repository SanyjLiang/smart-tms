/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "stdafx.h"
#include "VehicleListDAO.h"
#include "SelectionSearch.h"
#include "SelectionSql.h"
#include "Mapper.h"

namespace {
void appendFilters(std::string& query, SqlParams& params, int64_t enterpriseId,
    const std::string& vehicleNumber)
{
    if (enterpriseId <= 0) throw std::invalid_argument("Invalid enterprise ID");
    query += " WHERE v.enterprise_id = ? AND v.deleted_flag = 0 AND v.audit_status = 2 AND v.disabled_flag = 0";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    if (!vehicleNumber.empty())
    {
        query += " AND v.vehicle_number LIKE ? ESCAPE '!'";
        SQLPARAMS_PUSH(params, "s", std::string, makeSelectionSearchPattern(vehicleNumber));
    }
}

class VehicleSelectionMapper : public Mapper<VehicleSelectionRow>
{
public:
    VehicleSelectionRow mapper(ResultSet* resultSet) const override
    {
        VehicleSelectionRow row{};
        row.vehicleId = resultSet->getInt64("vehicle_id");
        if (!resultSet->isNull("vehicle_number")) row.vehicleNumber = resultSet->getString("vehicle_number");
        return row;
    }
};
}

uint64_t VehicleListDAO::count(int64_t enterpriseId, const std::string& vehicleNumber)
{
    std::string query = "SELECT COUNT(*) FROM t_vehicle v";
    SqlParams params;
    appendFilters(query, params, enterpriseId, vehicleNumber);
    return selection_sql::count(sqlSession, query, params);
}

std::list<VehicleSelectionRow> VehicleListDAO::selectAll(int64_t enterpriseId,
    const std::string& vehicleNumber, uint64_t offset, uint64_t pageSize)
{
    if (pageSize == 0) throw std::invalid_argument("Page size must be positive");
    std::string query = "SELECT v.vehicle_id, v.vehicle_number FROM t_vehicle v";
    SqlParams params;
    appendFilters(query, params, enterpriseId, vehicleNumber);
    query += " ORDER BY v.vehicle_id LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);
    return selection_sql::select<VehicleSelectionRow>(sqlSession, query, VehicleSelectionMapper(), params);
}
