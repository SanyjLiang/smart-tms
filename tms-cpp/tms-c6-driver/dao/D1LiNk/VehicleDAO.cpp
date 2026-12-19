/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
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
#include "SqlTransaction.h"
#include "Message.h"
#include "id/SnowFlake.h"

namespace
{
std::optional<std::string> lockActiveDriver(SqlTransaction& db, uint64_t enterpriseId, uint64_t driverId)
{
    // Serialize plate checks and vehicle writes for the same enterprise.
    SqlParams enterprise;
    SQLPARAMS_PUSH(enterprise, "ull", uint64_t, enterpriseId);
    if (!db.exists(
        "SELECT enterprise_id FROM t_oa_enterprise "
        "WHERE enterprise_id = ? AND deleted_flag = 0 AND disabled_flag = 0 FOR UPDATE",
        enterprise)) {
        return std::nullopt;
    }

    SqlParams driver;
    SQLPARAMS_PUSH(driver, "ull", uint64_t, driverId);
    SQLPARAMS_PUSH(driver, "ull", uint64_t, enterpriseId);
    return db.queryOne(
        "SELECT driver_name FROM t_driver WHERE driver_id = ? AND enterprise_id = ? "
        "AND deleted_flag = 0 AND status = 1 FOR UPDATE",
        driver, [](ResultSet& row) -> std::optional<std::string> {
            return row.getString("driver_name").asStdString();
        });
}

bool plateExists(SqlTransaction& db, uint64_t enterpriseId, const std::string& plate, uint64_t ignoredVehicle)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "s", std::string, plate);
    SQLPARAMS_PUSH(params, "ull", uint64_t, ignoredVehicle);
    return db.exists(
        "SELECT vehicle_id FROM t_vehicle WHERE enterprise_id = ? AND vehicle_number = ? "
        "AND deleted_flag = 0 AND vehicle_id <> ? LIMIT 1",
        params);
}

bool validVehicleType(SqlTransaction& db, const std::optional<std::string>& vehicleType)
{
    if (!vehicleType || vehicleType->empty()) return true;

    SqlParams params;
    SQLPARAMS_PUSH(params, "s", std::string, *vehicleType);
    // Match codes exactly so the tractor check uses the same code as the dictionary.
    return db.exists(
        "SELECT v.dict_value_id FROM t_dict_value v "
        "JOIN t_dict_key k ON k.dict_key_id = v.dict_key_id "
        "WHERE k.key_code = 'vehicleType' AND k.deleted_flag = 0 "
        "AND v.deleted_flag = 0 AND CAST(v.value_code AS BINARY) = CAST(? AS BINARY) LIMIT 1",
        params);
}

bool validBracket(SqlTransaction& db, uint64_t enterpriseId, uint64_t bracketId)
{
    if (bracketId == 0) return true;
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, bracketId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    return db.exists(
        "SELECT bracket_id FROM t_bracket WHERE bracket_id = ? AND enterprise_id = ? "
        "AND deleted_flag = 0 FOR SHARE",
        params);
}

bool requiresBracket(const std::string& type)
{
    // The initial dictionary defines Q10-Q12, Q20-Q22 and Q30-Q32 as tractor types.
    return type.size() == 3 && type[0] == 'Q' &&
           type[1] >= '1' && type[1] <= '3' && type[2] >= '0' && type[2] <= '2';
}

uint64_t nextId()
{
    const auto id = SnowFlake::getInstance()->nextId();
    if (id == 0) {
        throw std::runtime_error("Could not generate a vehicle identifier");
    }
    return id;
}

struct CurrentVehicle
{
    uint64_t bracketId;
    std::string type;
};

std::optional<CurrentVehicle> findEditableVehicle(SqlTransaction& db, uint64_t enterpriseId,
                                                   uint64_t driverId, uint64_t vehicleId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
    return db.queryOne(
        "SELECT v.bracket_id, v.vehicle_type FROM t_vehicle v JOIN t_driver_vehicle dv "
        "ON dv.vehicle_id = v.vehicle_id WHERE v.vehicle_id = ? AND v.enterprise_id = ? "
        "AND dv.driver_id = ? AND v.deleted_flag = 0 AND v.disabled_flag = 0 FOR UPDATE",
        params, [](ResultSet& row) -> std::optional<CurrentVehicle> {
            return CurrentVehicle{
                row.isNull("bracket_id") ? 0 : row.getUInt64("bracket_id"),
                row.isNull("vehicle_type") ? "" : row.getString("vehicle_type").asStdString(),
            };
        });
}
}

ResultStatus D1VehicleDAO::insert(const VehicleWrite& vehicle, uint64_t enterpriseId, uint64_t driverId)
{
    SqlTransaction db;
    auto driverName = lockActiveDriver(db, enterpriseId, driverId);
    if (!driverName) return RS_FORBIDDEN;
    if (!validVehicleType(db, vehicle.vehicleType)) return RS_PARAMS_INVALID;
    const auto bracketId = vehicle.bracketId.value_or(0);
    if ((requiresBracket(vehicle.vehicleType.value_or("")) && bracketId == 0) ||
        !validBracket(db, enterpriseId, bracketId)) return RS_PARAMS_INVALID;
    if (plateExists(db, enterpriseId, vehicle.plate, 0)) {
        return ResultStatus("Vehicle plate already exists", 9999);
    }

    const auto vehicleId = nextId();
    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
    SQLPARAMS_PUSH(params, "s", std::string, *driverName);
    std::string columns = "vehicle_id, enterprise_id, create_user_id, create_user_name, create_user_type, create_user_type_desc";
    std::string values = "?, ?, ?, ?, 2, 'driver'";
    for (const auto& column : vehicle.columns) {
        columns += ", ";
        columns += column.name;
        values += ", ?";
        params.push_back(column.value);
    }
    if (db.execute("INSERT INTO t_vehicle (" + columns + ") VALUES (" + values + ")", params) != 1) {
        return RS_SERVER_ERROR;
    }

    SqlParams link;
    SQLPARAMS_PUSH(link, "ull", uint64_t, nextId());
    SQLPARAMS_PUSH(link, "ull", uint64_t, driverId);
    SQLPARAMS_PUSH(link, "ull", uint64_t, vehicleId);
    if (db.execute("INSERT INTO t_driver_vehicle (driver_vehicle_id, driver_id, vehicle_id) VALUES (?, ?, ?)", link) != 1) {
        return RS_SERVER_ERROR;
    }
    db.commit();
    return RS_SUCCESS;
}

ResultStatus D1VehicleDAO::update(const VehicleWrite& vehicle, uint64_t enterpriseId, uint64_t driverId, uint64_t vehicleId)
{
    SqlTransaction db;
    auto driverName = lockActiveDriver(db, enterpriseId, driverId);
    if (!driverName) return RS_FORBIDDEN;
    auto existing = findEditableVehicle(db, enterpriseId, driverId, vehicleId);
    if (!existing) return RS_FORBIDDEN;
    if (!validVehicleType(db, vehicle.vehicleType)) return RS_PARAMS_INVALID;
    const auto bracketId = vehicle.bracketId.value_or(existing->bracketId);
    if ((requiresBracket(vehicle.vehicleType.value_or(existing->type)) && bracketId == 0) ||
        (vehicle.bracketId && !validBracket(db, enterpriseId, bracketId))) return RS_PARAMS_INVALID;
    if (plateExists(db, enterpriseId, vehicle.plate, vehicleId)) {
        return ResultStatus("Vehicle plate already exists", 9999);
    }

    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", uint64_t, driverId);
    SQLPARAMS_PUSH(params, "s", std::string, *driverName);
    // Any driver edit sends the vehicle back to pending audit (audit_status = 1).
    std::string query = "UPDATE t_vehicle SET update_user_id = ?, update_user_name = ?, audit_status = 1";
    for (const auto& column : vehicle.columns) {
        query += ", ";
        query += column.name;
        query += " = ?";
        params.push_back(column.value);
    }
    query += " WHERE vehicle_id = ? AND enterprise_id = ? AND deleted_flag = 0 AND disabled_flag = 0";
    SQLPARAMS_PUSH(params, "ull", uint64_t, vehicleId);
    SQLPARAMS_PUSH(params, "ull", uint64_t, enterpriseId);
    db.execute(query, params);
    db.commit();
    return RS_SUCCESS;
}
