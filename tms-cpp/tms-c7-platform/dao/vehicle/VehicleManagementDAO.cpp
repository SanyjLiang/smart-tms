/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/26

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
#include "VehicleManagementDAO.h"

#include <sstream>
#include <stdexcept>

#include "DbInit.h"

namespace {

using PreparedQuery = std::unique_ptr<sql::PreparedStatement>;
using Rows = std::unique_ptr<sql::ResultSet>;

std::string idParameters(const std::vector<std::int64_t>& ids)
{
    std::string parameters = "?";
    for (std::size_t index = 1; index < ids.size(); ++index)
        parameters += ",?";
    return parameters;
}

void bindIds(sql::PreparedStatement& statement, unsigned int index, const std::vector<std::int64_t>& ids)
{
    for (auto id : ids)
        statement.setInt64(index++, id);
}

oatpp::String readText(const sql::ResultSet& row, const char* column)
{
    if (row.isNull(column))
        return nullptr;
    return row.getString(column).asStdString();
}

void mapTrailer(const sql::ResultSet& row, TrailerDTO& dto)
{
    dto.bracketId = row.getInt64("bracket_id");
    dto.bracketNo = readText(row, "bracket_no");
    dto.shorthandCode = readText(row, "shorthand_code");
    dto.managerId = row.isNull("manager_id") ? oatpp::Int64{} : oatpp::Int64(row.getInt64("manager_id"));
    dto.managerName = readText(row, "manager_name");
    dto.businessMode = row.getInt("business_mode");
    dto.type = readText(row, "type");
    dto.weight = row.isNull("weight") ? oatpp::Float64{} : oatpp::Float64(row.getDouble("weight"));
    dto.tonnage = row.isNull("tonnage") ? oatpp::Float64{} : oatpp::Float64(row.getDouble("tonnage"));
    dto.auditStatus = row.getInt("audit_status");
    dto.commercialExpireTime = readText(row, "commercial_expire_time");
    dto.compulsoryTrafficExpireTime = readText(row, "compulsory_expire_time");
    dto.createUserName = readText(row, "create_user_name");
    dto.createUserType = row.getInt("create_user_type");
    dto.createTime = readText(row, "create_time");
}

oatpp::List<TrailerFileDTO::Wrapper> mapFiles(const oatpp::String& references)
{
    auto files = oatpp::List<TrailerFileDTO::Wrapper>::createShared();
    std::istringstream input(references.getValue(""));
    std::string key;
    while (std::getline(input, key, ','))
    {
        const auto first = key.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
            continue;
        key = key.substr(first, key.find_last_not_of(" \t\r\n") - first + 1);
        auto file = TrailerFileDTO::createShared();
        file->fileKey = key;
        const auto path = key.substr(0, key.find_first_of("?#"));
        const auto separator = path.find_last_of('/');
        file->fileName = separator == std::string::npos ? path : path.substr(separator + 1);
        file->fileUrl = nullptr;
        if (key.compare(0, 8, "https://") == 0 || key.compare(0, 7, "http://") == 0)
            file->fileUrl = key;
        files->push_back(file);
    }
    return files;
}

TrailerInsuranceDTO::Wrapper mapInsurance(const sql::ResultSet& row)
{
    auto dto = TrailerInsuranceDTO::createShared();
    dto->insuranceId = row.getInt64("insurance_id");
    dto->policyNumber = readText(row, "policy_number");
    dto->insuranceType = row.getInt("insurance_type");
    dto->insuranceCompanyName = readText(row, "insurance_company_name");
    dto->insuranceAmount = row.getDouble("insurance_amount");
    dto->policyInsuranceAmount = row.getDouble("policy_insurance_amount");
    dto->effectDate = readText(row, "effect_date");
    dto->expireDate = readText(row, "expire_date");
    return dto;
}

const char* TRAILER_COLUMNS = R"sql(
    SELECT b.*,
           e.actual_name AS manager_name,
           (SELECT MAX(i.expire_date) FROM t_insurance i WHERE i.enterprise_id = b.enterprise_id
            AND i.module_type = 2 AND i.module_id = b.bracket_id AND i.deleted_flag = 0
            AND i.insurance_type = 1) AS commercial_expire_time,
           (SELECT MAX(i.expire_date) FROM t_insurance i WHERE i.enterprise_id = b.enterprise_id
            AND i.module_type = 2 AND i.module_id = b.bracket_id AND i.deleted_flag = 0
            AND i.insurance_type = 2) AS compulsory_expire_time
    FROM t_bracket b LEFT JOIN t_employee e
      ON e.employee_id = b.manager_id AND e.enterprise_id = b.enterprise_id AND e.deleted_flag = 0
)sql";

const char* TRAILER_SCOPE = " WHERE b.enterprise_id = ? AND b.deleted_flag = 0";

} // 匿名命名空间

VehicleManagementDAO::VehicleManagementDAO()
    : pool(DbInit::getConnPool()), connection(pool ? pool->GetConnection() : nullptr)
{
    if (!connection)
        throw std::runtime_error("Database connection unavailable");
}

VehicleManagementDAO::~VehicleManagementDAO()
{
    try
    {
        if (transactionOpen)
            connection->rollback();
        connection->setAutoCommit(true);
    }
    catch (...)
    {
        try { connection->close(); }
        catch (...) {}
    }
    pool->ReleaseConnection(connection);
}

void VehicleManagementDAO::begin()
{
    const std::unique_ptr<sql::Statement> statement(connection->createStatement());
    statement->execute("SET TRANSACTION ISOLATION LEVEL REPEATABLE READ");
    connection->setAutoCommit(false);
    transactionOpen = true;
}

void VehicleManagementDAO::commit()
{
    connection->commit();
    transactionOpen = false;
}

std::vector<int> VehicleManagementDAO::selectVehicleStatuses(std::int64_t enterpriseId,
                                                            const std::vector<std::int64_t>& ids)
{
    PreparedQuery statement(connection->prepareStatement(
        "SELECT audit_status FROM t_vehicle WHERE enterprise_id = ? AND deleted_flag = 0 "
        "AND vehicle_id IN (" + idParameters(ids) + ") ORDER BY vehicle_id FOR UPDATE"));
    statement->setInt64(1, enterpriseId);
    bindIds(*statement, 2, ids);
    Rows rows(statement->executeQuery());
    std::vector<int> statuses;
    while (rows->next())
        statuses.push_back(rows->getInt(1));
    return statuses;
}

bool VehicleManagementDAO::hasValidWaybill(const std::vector<std::int64_t>& ids)
{
    // 使用车辆索引，使加锁查询覆盖符合条件的车辆编号范围。
    PreparedQuery statement(connection->prepareStatement(
        "SELECT waybill_id FROM t_waybill FORCE INDEX (idx_vehicle_id) WHERE waybill_status <> 50 "
        "AND vehicle_id IN (" + idParameters(ids) + ") LIMIT 1 FOR UPDATE"));
    bindIds(*statement, 1, ids);
    Rows rows(statement->executeQuery());
    return rows->next();
}

int VehicleManagementDAO::markVehiclesDeleted(std::int64_t enterpriseId, const std::vector<std::int64_t>& ids,
                                              std::int64_t operatorId, const std::string& operatorName)
{
    PreparedQuery statement(connection->prepareStatement(
        "UPDATE t_vehicle SET deleted_flag = 1, update_user_id = ?, update_user_name = ? "
        "WHERE enterprise_id = ? AND deleted_flag = 0 AND vehicle_id IN (" + idParameters(ids) + ")"));
    statement->setInt64(1, operatorId);
    statement->setString(2, operatorName);
    statement->setInt64(3, enterpriseId);
    bindIds(*statement, 4, ids);
    return statement->executeUpdate();
}

void VehicleManagementDAO::removeDriverBindings(const std::vector<std::int64_t>& ids)
{
    PreparedQuery statement(connection->prepareStatement(
        "DELETE FROM t_driver_vehicle WHERE vehicle_id IN (" + idParameters(ids) + ")"));
    bindIds(*statement, 1, ids);
    statement->executeUpdate();
}

int VehicleManagementDAO::updateVehicleAudit(std::int64_t enterpriseId, const std::vector<std::int64_t>& ids,
                                             int status, const std::string& remark,
                                             std::int64_t operatorId, const std::string& operatorName)
{
    PreparedQuery statement(connection->prepareStatement(
        "UPDATE t_vehicle SET audit_status = ?, audit_remark = ?, update_user_id = ?, update_user_name = ? "
        "WHERE enterprise_id = ? AND deleted_flag = 0 AND audit_status = 1 "
        "AND vehicle_id IN (" + idParameters(ids) + ")"));
    statement->setInt(1, status);
    statement->setString(2, remark);
    statement->setInt64(3, operatorId);
    statement->setString(4, operatorName);
    statement->setInt64(5, enterpriseId);
    bindIds(*statement, 6, ids);
    return statement->executeUpdate();
}

TrailerPageDTO::Wrapper VehicleManagementDAO::selectTrailerPage(std::int64_t enterpriseId, const TrailerQuery& query)
{
    const auto keywords = query.keyWords.getValue("");
    const auto type = query.type.getValue("");
    const auto businessMode = query.businessMode.getValue(0);
    const auto auditStatus = query.auditStatus.getValue(0);
    std::string conditions = TRAILER_SCOPE;
    if (!keywords.empty())
        conditions += " AND (INSTR(b.bracket_no, ?) OR INSTR(b.shorthand_code, ?) OR INSTR(b.create_user_name, ?))";
    if (!type.empty())
        conditions += " AND INSTR(b.type, ?)";
    if (businessMode != 0)
        conditions += " AND b.business_mode = ?";
    if (auditStatus != 0)
        conditions += " AND b.audit_status = ?";

    const auto bindFilters = [&](sql::PreparedStatement& statement) {
        unsigned int index = 1;
        statement.setInt64(index++, enterpriseId);
        if (!keywords.empty())
        {
            statement.setString(index++, keywords);
            statement.setString(index++, keywords);
            statement.setString(index++, keywords);
        }
        if (!type.empty())
            statement.setString(index++, type);
        if (businessMode != 0)
            statement.setInt(index++, businessMode);
        if (auditStatus != 0)
            statement.setInt(index++, auditStatus);
        return index;
    };

    PreparedQuery count(connection->prepareStatement("SELECT COUNT(*) FROM t_bracket b" + conditions));
    bindFilters(*count);
    Rows countRows(count->executeQuery());
    countRows->next();
    const auto total = countRows->getInt64(1);
    const auto pageIndex = query.pageIndex.getValue(1);
    const auto pageSize = query.pageSize.getValue(10);
    const auto offset = (pageIndex - 1) * pageSize;
    const auto pages = total / pageSize + (total % pageSize != 0);
    auto results = oatpp::List<TrailerDTO::Wrapper>::createShared();
    if (offset < static_cast<std::uint64_t>(total))
    {
        PreparedQuery statement(connection->prepareStatement(
            TRAILER_COLUMNS + conditions + " ORDER BY b.create_time DESC, b.bracket_id DESC LIMIT ? OFFSET ?"));
        auto index = bindFilters(*statement);
        statement->setUInt64(index++, pageSize);
        statement->setUInt64(index, offset);
        Rows rows(statement->executeQuery());
        while (rows->next())
        {
            auto dto = TrailerDTO::createShared();
            mapTrailer(*rows, *dto.get());
            results->push_back(dto);
        }
    }
    auto page = TrailerPageDTO::createShared();
    page->initAll(pageIndex, pageSize, total, static_cast<std::int64_t>(pages), results);
    return page;
}

TrailerDetailDTO::Wrapper VehicleManagementDAO::selectTrailerDetail(std::int64_t enterpriseId, std::int64_t bracketId)
{
    PreparedQuery statement(connection->prepareStatement(
        std::string(TRAILER_COLUMNS) + TRAILER_SCOPE + " AND b.bracket_id = ?"));
    statement->setInt64(1, enterpriseId);
    statement->setInt64(2, bracketId);
    Rows rows(statement->executeQuery());
    if (!rows->next())
        return nullptr;

    auto dto = TrailerDetailDTO::createShared();
    mapTrailer(*rows, *dto.get());
    dto->owner = readText(*rows, "owner");
    dto->vin = readText(*rows, "vin");
    dto->plateColorCode = rows->isNull("plate_color_code") ? oatpp::Int32{} : oatpp::Int32(rows->getInt("plate_color_code"));
    dto->nature = readText(*rows, "nature");
    dto->issuingOrganizations = readText(*rows, "issuing_organizations");
    auto readDate = [&](const char* column) -> oatpp::String {
        auto value = readText(*rows, column);
        return value ? oatpp::String(value->substr(0, 10)) : nullptr;
    };
    dto->registerTime = readDate("register_time");
    dto->issueTime = readDate("issue_time");
    dto->expireTime = readDate("expire_time");
    dto->drivingLicensePic = mapFiles(readText(*rows, "driving_license_pic"));
    dto->drivingLicenseEctypePic = mapFiles(readText(*rows, "driving_license_ectype_pic"));
    dto->drivingLicenseAttachment = mapFiles(readText(*rows, "driving_license_attachment"));
    dto->drivingLicenseEctypeAttachment = mapFiles(readText(*rows, "driving_license_ectype_attachment"));
    dto->auditRemark = readText(*rows, "audit_remark");
    dto->remark = readText(*rows, "remark");

    PreparedQuery insurance(connection->prepareStatement(R"sql(
        SELECT i.*, (SELECT MIN(v.value_name) FROM t_dict_value v JOIN t_dict_key k
                     ON k.dict_key_id = v.dict_key_id
                     WHERE k.key_code = 'insuranceCompanyCode' AND k.deleted_flag = 0 AND v.deleted_flag = 0
                       AND v.value_code = i.insurance_company_code COLLATE utf8mb4_general_ci) AS insurance_company_name
        FROM t_insurance i
        WHERE i.enterprise_id = ? AND i.module_id = ? AND i.module_type = 2 AND i.deleted_flag = 0
        ORDER BY i.expire_date DESC, i.insurance_id DESC
    )sql"));
    insurance->setInt64(1, enterpriseId);
    insurance->setInt64(2, bracketId);
    Rows policies(insurance->executeQuery());
    dto->insuranceList = oatpp::List<TrailerInsuranceDTO::Wrapper>::createShared();
    while (policies->next())
        dto->insuranceList->push_back(mapInsurance(*policies));
    return dto;
}

std::optional<int> VehicleManagementDAO::selectTrailerStatus(std::int64_t enterpriseId, std::int64_t bracketId)
{
    PreparedQuery statement(connection->prepareStatement(
        "SELECT audit_status FROM t_bracket WHERE enterprise_id = ? AND deleted_flag = 0 AND bracket_id = ? FOR UPDATE"));
    statement->setInt64(1, enterpriseId);
    statement->setInt64(2, bracketId);
    Rows rows(statement->executeQuery());
    if (!rows->next())
        return std::nullopt;
    return rows->getInt(1);
}

int VehicleManagementDAO::updateTrailerAudit(std::int64_t enterpriseId, std::int64_t bracketId, int status,
                                             const std::string& remark, std::int64_t operatorId,
                                             const std::string& operatorName)
{
    PreparedQuery statement(connection->prepareStatement(
        "UPDATE t_bracket SET audit_status = ?, audit_remark = ?, update_user_id = ?, update_user_name = ? "
        "WHERE enterprise_id = ? AND deleted_flag = 0 AND bracket_id = ? AND audit_status = 1"));
    statement->setInt(1, status);
    statement->setString(2, remark);
    statement->setInt64(3, operatorId);
    statement->setString(4, operatorName);
    statement->setInt64(5, enterpriseId);
    statement->setInt64(6, bracketId);
    return statement->executeUpdate();
}
