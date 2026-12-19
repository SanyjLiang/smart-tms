/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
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
#include "VehicleMapper.h"
#include "VehicleListMapper.h"
#include <sstream>
#include <string>

#include <set>
#include <stdexcept>

namespace {

bool hasActiveReference(sql::Connection& connection, const char* query, std::int64_t id, std::int64_t enterpriseId)
{
    const std::unique_ptr<sql::PreparedStatement> statement(connection.prepareStatement(query));
    statement->setInt64(1, id);
    statement->setInt64(2, enterpriseId);
    const std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    return rows->next();
}

void checkDriverReferences(sql::Connection& connection, std::int64_t enterpriseId,
                           const std::set<std::int64_t>& driverIds)
{
    if (driverIds.empty())
    {
        return;
    }

    // 一次查验所有选中的司机，并将关联记录锁定到本次事务结束。
    std::string query = "SELECT driver_id FROM t_driver WHERE enterprise_id = ? "
                        "AND deleted_flag = 0 AND driver_id IN (?";
    for (std::size_t i = 1; i < driverIds.size(); ++i)
    {
        query += ", ?";
    }
    query += ") ORDER BY driver_id FOR SHARE";
    const std::unique_ptr<sql::PreparedStatement> statement(connection.prepareStatement(query));
    statement->setInt64(1, enterpriseId);
    unsigned int parameterIndex = 2;
    for (const auto driverId : driverIds)
    {
        statement->setInt64(parameterIndex++, driverId);
    }
    const std::unique_ptr<sql::ResultSet> rows(statement->executeQuery());
    if (rows->rowsCount() != driverIds.size())
    {
        throw std::invalid_argument("Selected drivers must belong to the vehicle enterprise and be active.");
    }
}

// 按已知事务结果归还连接。清理失败时关闭连接，连接池下次会重建它。
void restoreConnection(sql::Connection& connection, bool rollback) noexcept
{
    try
    {
        if (rollback)
        {
            connection.rollback();
        }
        connection.setAutoCommit(true);
    }
    catch (...)
    {
        try
        {
            connection.close();
        }
        catch (...)
        {
        }
    }
}

}

std::int64_t VehicleDAO::insertWithDrivers(const VehicleDO& vehicle,
                                          const std::vector<PtrDriverVehicleDO>& driverBindings)
{
    const auto vehicleId = vehicle.getVehicleIdPtr();
    const auto enterpriseId = vehicle.getEnterpriseIdPtr();
    if (!vehicleId || *vehicleId <= 0 || !enterpriseId || *enterpriseId <= 0)
    {
        throw std::invalid_argument("Creating a vehicle requires a vehicle id and an enterprise id.");
    }

    std::set<std::int64_t> driverIds;
    for (const auto& binding : driverBindings)
    {
        if (!binding || !binding->getDriverVehicleIdPtr() || binding->getDriverVehicleId() <= 0 ||
            !binding->getVehicleIdPtr() || binding->getVehicleId() != *vehicleId ||
            !binding->getDriverIdPtr() || binding->getDriverId() <= 0 ||
            !driverIds.insert(binding->getDriverId()).second)
        {
            throw std::invalid_argument("Invalid or duplicate driver binding for the new vehicle.");
        }
    }

    auto* connection = sqlSession->getConnection();
    if (!connection)
    {
        throw std::runtime_error("Vehicle database connection is unavailable.");
    }
    if (!connection->getAutoCommit())
    {
        throw std::logic_error("Vehicle creation requires a connection outside a transaction.");
    }
    {
        const std::unique_ptr<sql::Statement> charset(connection->createStatement());
        charset->execute("SET NAMES utf8mb4");
    }
    connection->setAutoCommit(false);
    try
    {
        // 挂车、负责人和司机均按车辆所属企业查验，可选字段省略时跳过查验。
        const auto bracketId = vehicle.getBracketIdPtr();
        if (bracketId && !hasActiveReference(*connection,
            "SELECT bracket_id FROM t_bracket WHERE bracket_id = ? AND enterprise_id = ? AND deleted_flag = 0 FOR SHARE",
            *bracketId, *enterpriseId))
        {
            throw std::invalid_argument("Selected trailer does not belong to the vehicle enterprise or has been deleted.");
        }
        const auto managerId = vehicle.getManagerIdPtr();
        if (managerId && !hasActiveReference(*connection,
            "SELECT employee_id FROM t_employee WHERE employee_id = ? AND enterprise_id = ? AND deleted_flag = 0 FOR SHARE",
            *managerId, *enterpriseId))
        {
            throw std::invalid_argument("Selected manager does not belong to the vehicle enterprise or has been deleted.");
        }
        checkDriverReferences(*connection, *enterpriseId, driverIds);

        // 复用 DO 列映射，省略未赋值列，让数据库填充待审核状态和创建时间等默认值。
        if (BaseDAO::insert(vehicle) != 1)
        {
            throw std::runtime_error("Failed to insert the vehicle.");
        }
        for (const auto& binding : driverBindings)
        {
            if (BaseDAO::insert(*binding) != 1)
            {
                throw std::runtime_error("Failed to insert a vehicle driver binding.");
            }
        }
        connection->commit();
    }
    catch (...)
    {
        restoreConnection(*connection, true);
        throw;
    }
    restoreConnection(*connection, false);
    return *vehicleId;
}

namespace
{
    // 查询列必须和 VehicleMapper 中读取的列一致。
    const std::string VEHICLE_SELECT_COLUMNS =
        "vehicle_id, enterprise_id, business_mode, shorthand, "
        "vehicle_number, province, province_name, city, city_name, "
        "district, district_name, vehicle_plate_color_code, "
        "vehicle_type, gross_mass, vehicle_tonnage, curb_weight, "
        "traction_weight, gabarite, owner, owner_type, vin, license_no, "
        "nature, engine_number, vehicle_registration_certificate_no, "
        "vehicle_energy_type, bracket_id, driving_license_attachment, "
        "issuing_organizations, register_date, issue_date, expire_date, "
        "driving_license_ectype_attachment, "
        "road_transport_certificate_number, "
        "road_transport_certificate_attachment, "
        "road_transport_business_license_number, "
        "road_transport_certificate_expire_date, "
        "road_transport_certificate_start_date, "
        "vehicle_audit_expire_date, rely_enterprise_name, "
        "rely_enterprise_attachment, rely_enterprise_expire_date, "
        "rely_enterprise_business_license_attachment, "
        "rely_enterprise_unified_social_credit_code, "
        "rely_enterprise_road_transport_business_license_number, "
        "rely_enterprise_road_transport_business_license_attachment, "
        "rely_enterprise_road_transport_business_license_issue_date, "
        "rely_enterprise_road_transport_business_license_expire_date, "
        "manager_id, model, receive_user_name, receive_bank_name, "
        "receive_bank_no, remark, audit_remark, audit_status, "
        "disabled_flag, deleted_flag, create_user_id, create_user_name, "
        "create_user_type, create_user_type_desc, update_user_id, "
        "update_user_name, update_time, create_time";

    // 把“已经赋值的 DO 字段”拼成 SET 片段。
    // value 为空指针表示这次请求没有传这个字段，应该保持数据库原值。
    // 空字符串不是“未传值”：附件清空时 Service 会显式设置 std::string()。
    template <class T>
    void appendUpdateField(
        std::ostringstream& sql,
        SqlParams& params,
        bool& isFirst,
        const char* column,
        const char* sqlType,
        const std::shared_ptr<T>& value)
    {
        if (!value)
        {
            return;
        }

        if (!isFirst)
        {
            sql << ", ";
        }

        isFirst = false;
        sql << column << " = ?";

        // shared_ptr<void> 只借用原指针，不负责释放 DO 内部保存的数据。
        std::shared_ptr<void> erasedValue = value;
        params.emplace_back(SqlParam(sqlType, erasedValue));
    }
}

PtrVehicleDO VehicleDAO::selectById(
    int64_t vehicleId,
    int64_t enterpriseId)
{
    // 车辆必须同时满足主键、企业 ID 和未软删除三个条件。
    const std::string sql =
        "SELECT " + VEHICLE_SELECT_COLUMNS + " FROM t_vehicle "
        "WHERE vehicle_id = ? AND enterprise_id = ? AND deleted_flag = 0";

    SqlParams params;
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(vehicleId)));
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(enterpriseId)));

    VehicleMapper mapper;
    return getSqlSession()->executeQueryOne<PtrVehicleDO, VehicleMapper>(
        sql,
        mapper,
        params);
}

bool VehicleDAO::existsByVehicleNumber(
    const std::string& vehicleNumber,
    int64_t enterpriseId,
    int64_t excludeVehicleId)
{
    // 同一个车牌只在当前企业内比较，其他企业使用相同车牌是允许的。
    const std::string sql =
        "SELECT COUNT(*) FROM t_vehicle "
        "WHERE enterprise_id = ? AND vehicle_number = ? "
        "AND vehicle_id <> ? AND deleted_flag = 0";

    SqlParams params;
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(enterpriseId)));
    params.emplace_back(SqlParam(
        "s",
        std::make_shared<std::string>(vehicleNumber)));
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(excludeVehicleId)));

    return getSqlSession()->executeQueryNumerical(sql, params) > 0;
}

int VehicleDAO::updateVehicle(
    const VehicleDO& data,
    int64_t enterpriseId)
{
    std::ostringstream sql;
    SqlParams params;
    bool isFirst = true;

    sql << "UPDATE t_vehicle SET ";

    // 基本信息。
    appendUpdateField(
        sql, params, isFirst, "business_mode", "i",
        data.getBusinessModePtr());
    appendUpdateField(
        sql, params, isFirst, "shorthand", "s",
        data.getShorthandPtr());
    appendUpdateField(
        sql, params, isFirst, "vehicle_number", "s",
        data.getVehicleNumberPtr());

    // 车籍地编码在 zo_tms 中是 int unsigned，参数类型使用 ui。
    appendUpdateField(
        sql, params, isFirst, "province", "ui",
        data.getProvincePtr());
    appendUpdateField(
        sql, params, isFirst, "province_name", "s",
        data.getProvinceNamePtr());
    appendUpdateField(
        sql, params, isFirst, "city", "ui",
        data.getCityPtr());
    appendUpdateField(
        sql, params, isFirst, "city_name", "s",
        data.getCityNamePtr());
    appendUpdateField(
        sql, params, isFirst, "district", "ui",
        data.getDistrictPtr());
    appendUpdateField(
        sql, params, isFirst, "district_name", "s",
        data.getDistrictNamePtr());

    // 行驶证车辆参数。
    appendUpdateField(
        sql, params, isFirst, "vehicle_plate_color_code", "i",
        data.getVehiclePlateColorCodePtr());
    appendUpdateField(
        sql, params, isFirst, "vehicle_type", "s",
        data.getVehicleTypePtr());
    appendUpdateField(
        sql, params, isFirst, "gross_mass", "d",
        data.getGrossMassPtr());
    appendUpdateField(
        sql, params, isFirst, "vehicle_tonnage", "d",
        data.getVehicleTonnagePtr());
    appendUpdateField(
        sql, params, isFirst, "curb_weight", "d",
        data.getCurbWeightPtr());
    appendUpdateField(
        sql, params, isFirst, "traction_weight", "d",
        data.getTractionWeightPtr());
    appendUpdateField(
        sql, params, isFirst, "gabarite", "s",
        data.getGabaritePtr());
    appendUpdateField(
        sql, params, isFirst, "owner", "s",
        data.getOwnerPtr());
    appendUpdateField(
        sql, params, isFirst, "owner_type", "i",
        data.getOwnerTypePtr());
    appendUpdateField(
        sql, params, isFirst, "vin", "s",
        data.getVinPtr());
    appendUpdateField(
        sql, params, isFirst, "license_no", "s",
        data.getLicenseNoPtr());
    appendUpdateField(
        sql, params, isFirst, "nature", "s",
        data.getNaturePtr());
    appendUpdateField(
        sql, params, isFirst, "engine_number", "s",
        data.getEngineNumberPtr());
    appendUpdateField(
        sql, params, isFirst, "vehicle_registration_certificate_no", "s",
        data.getRegistrationCertificateNoPtr());
    appendUpdateField(
        sql, params, isFirst, "vehicle_energy_type", "s",
        data.getVehicleEnergyTypePtr());

    // 挂车、行驶证和附件字段。
    appendUpdateField(
        sql, params, isFirst, "bracket_id", "ll",
        data.getBracketIdPtr());
    appendUpdateField(
        sql, params, isFirst, "driving_license_attachment", "s",
        data.getDrivingLicenseAttachmentPtr());
    appendUpdateField(
        sql, params, isFirst, "issuing_organizations", "s",
        data.getIssuingOrganizationsPtr());
    appendUpdateField(
        sql, params, isFirst, "register_date", "dt",
        data.getRegisterDatePtr());
    appendUpdateField(
        sql, params, isFirst, "issue_date", "dt",
        data.getIssueDatePtr());
    appendUpdateField(
        sql, params, isFirst, "expire_date", "dt",
        data.getExpireDatePtr());
    appendUpdateField(
        sql, params, isFirst, "driving_license_ectype_attachment", "s",
        data.getDrivingLicenseEctypeAttachmentPtr());

    // 道路运输证信息。
    appendUpdateField(
        sql, params, isFirst, "road_transport_certificate_number", "s",
        data.getRoadTransportCertificateNumberPtr());
    appendUpdateField(
        sql, params, isFirst, "road_transport_certificate_attachment", "s",
        data.getRoadTransportCertificateAttachmentPtr());
    appendUpdateField(
        sql, params, isFirst, "road_transport_business_license_number", "s",
        data.getRoadTransportBusinessLicenseNumberPtr());
    appendUpdateField(
        sql, params, isFirst, "road_transport_certificate_expire_date", "dt",
        data.getRoadTransportCertificateExpireDatePtr());
    appendUpdateField(
        sql, params, isFirst, "road_transport_certificate_start_date", "dt",
        data.getRoadTransportCertificateStartDatePtr());
    appendUpdateField(
        sql, params, isFirst, "vehicle_audit_expire_date", "dt",
        data.getVehicleAuditExpireDatePtr());

    // 挂靠信息。
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_name", "s",
        data.getRelyEnterpriseNamePtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_attachment", "s",
        data.getRelyEnterpriseAttachmentPtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_expire_date", "dt",
        data.getRelyEnterpriseExpireDatePtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_business_license_attachment", "s",
        data.getRelyEnterpriseBusinessLicenseAttachmentPtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_unified_social_credit_code", "s",
        data.getRelyEnterpriseUnifiedSocialCreditCodePtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_road_transport_business_license_number", "s",
        data.getRelyEnterpriseRoadTransportBusinessLicenseNumberPtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_road_transport_business_license_attachment", "s",
        data.getRelyEnterpriseRoadTransportBusinessLicenseAttachmentPtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_road_transport_business_license_issue_date", "dt",
        data.getRelyEnterpriseRoadTransportBusinessLicenseIssueDatePtr());
    appendUpdateField(
        sql, params, isFirst, "rely_enterprise_road_transport_business_license_expire_date", "dt",
        data.getRelyEnterpriseRoadTransportBusinessLicenseExpireDatePtr());

    // 负责人、品牌型号和车主收款信息。
    appendUpdateField(
        sql, params, isFirst, "manager_id", "ll",
        data.getManagerIdPtr());
    appendUpdateField(
        sql, params, isFirst, "model", "s",
        data.getModelPtr());
    appendUpdateField(
        sql, params, isFirst, "receive_user_name", "s",
        data.getReceiveUserNamePtr());
    appendUpdateField(
        sql, params, isFirst, "receive_bank_name", "s",
        data.getReceiveBankNamePtr());
    appendUpdateField(
        sql, params, isFirst, "receive_bank_no", "s",
        data.getReceiveBankNoPtr());
    appendUpdateField(
        sql, params, isFirst, "remark", "s",
        data.getRemarkPtr());

    // 更新审计字段。
    // update_time 由 Service 或数据库维护；如果 Service 不设置，就不会覆盖它。
    appendUpdateField(
        sql, params, isFirst, "update_user_id", "ll",
        data.getUpdateUserIdPtr());
    appendUpdateField(
        sql, params, isFirst, "update_user_name", "s",
        data.getUpdateUserNamePtr());
    appendUpdateField(
        sql, params, isFirst, "update_time", "dt",
        data.getUpdateTimePtr());

    // 没有传任何可修改字段时直接返回 0，避免生成 SET WHERE 这样的非法 SQL。
    if (isFirst)
    {
        return 0;
    }

    // 车辆 ID 和企业 ID 一起进入 WHERE，防止跨企业修改。
    sql << " WHERE vehicle_id = ? AND enterprise_id = ? "
        << "AND deleted_flag = 0";

    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(data.getVehicleId())));
    params.emplace_back(SqlParam(
        "ll",
        std::make_shared<int64_t>(enterpriseId)));

    return getSqlSession()->executeUpdate(sql.str(), params);
}

std::string VehicleDAO::buildWhere(const VehicleQuery::Wrapper& query ,
    int64_t enterpriseId ,
    SqlParams& params)
{
    std::string where = " WHERE v.deleted_flag = 0 AND v.enterprise_id = ?";
    SQLPARAMS_PUSH(params , "ll" , int64_t , enterpriseId);

    if(query->keywords && !query->keywords.getValue("").empty())
    {
        where += " AND (v.vehicle_number LIKE CONCAT('%', ?, '%')"
            " OR v.shorthand LIKE CONCAT('%', ?, '%'))";
        SQLPARAMS_PUSH(params , "s" , std::string , query->keywords.getValue(""));
        SQLPARAMS_PUSH(params , "s" , std::string , query->keywords.getValue(""));
    }

    if(query->vehicleType && !query->vehicleType.getValue("").empty())
    {
        where += " AND v.vehicle_type = ?";
        SQLPARAMS_PUSH(params , "s" , std::string , query->vehicleType.getValue(""));
    }

    if(query->businessMode && query->businessMode.getValue(0) > 0)
    {
        where += " AND v.business_mode = ?";
        SQLPARAMS_PUSH(params , "i" , int32_t , query->businessMode.getValue(0));
    }

    if(query->auditStatus && query->auditStatus.getValue(0) > 0)
    {
        where += " AND v.audit_status = ?";
        SQLPARAMS_PUSH(params , "i" , int32_t , query->auditStatus.getValue(0));
    }

    if(query->disabledFlag)
    {
        where += " AND v.disabled_flag = ?";
        SQLPARAMS_PUSH(params , "i" , int32_t , query->disabledFlag.getValue(false) ? 1 : 0);
    }

    return where;
}

uint64_t VehicleDAO::count(const VehicleQuery::Wrapper& query , int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_vehicle v";
    sql += buildWhere(query , enterpriseId , params);
    return sqlSession->executeQueryNumerical(sql , params);
}

std::list<VehicleListRow> VehicleDAO::selectWithPage(
    const VehicleQuery::Wrapper& query ,
    int64_t enterpriseId)
{
    SqlParams params;

    std::string sql =
        "SELECT v.vehicle_id, v.vehicle_number, v.vehicle_type, v.business_mode, "
        "v.owner_type, v.audit_status, v.disabled_flag, b.bracket_no, "
        "GROUP_CONCAT(d.driver_name ORDER BY d.driver_name SEPARATOR ',') AS driver_names "
        "FROM t_vehicle v "
        "LEFT JOIN t_bracket b ON b.bracket_id = v.bracket_id "
        "AND b.enterprise_id = v.enterprise_id AND b.deleted_flag = 0 "
        "LEFT JOIN t_driver_vehicle dv ON dv.vehicle_id = v.vehicle_id "
        "LEFT JOIN t_driver d ON d.driver_id = dv.driver_id "
        "AND d.enterprise_id = v.enterprise_id AND d.deleted_flag = 0";

    sql += buildWhere(query , enterpriseId , params);

    sql += " GROUP BY v.vehicle_id, v.vehicle_number, v.vehicle_type, v.business_mode, "
        "v.owner_type, v.audit_status, v.disabled_flag, b.bracket_no, v.create_time";

    sql += " ORDER BY v.create_time DESC, v.vehicle_id DESC";

    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;

    sql += " LIMIT " + std::to_string(offset) + "," + std::to_string(pageSize);

    return sqlSession->executeQuery<VehicleListRow>(sql , VehicleListMapper() , params);
}
