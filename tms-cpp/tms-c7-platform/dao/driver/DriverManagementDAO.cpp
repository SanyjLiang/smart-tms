/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "DriverManagementDAO.h"
#include "dao/PlatformDatabase.h"
#include "dao/PlatformRow.h"
#include <map>

namespace {
using namespace platformdb;

const std::string DRIVER_JOINS =
    " FROM t_driver d LEFT JOIN t_oa_enterprise e ON e.enterprise_id=d.enterprise_id"
    " LEFT JOIN t_employee m ON m.employee_id=d.manager_id AND m.enterprise_id=d.enterprise_id AND m.deleted_flag=0 ";
const std::string DRIVER_COLUMNS = "d.*, e.enterprise_name, m.actual_name AS manager_name";

struct Filter {
    std::string sql = " WHERE d.enterprise_id=? AND d.deleted_flag=0";
    Values values;

    void add(const char* condition, Value value)
    {
        sql += condition;
        values.push_back(std::move(value));
    }
};

Filter driverFilter(const DriverQuery& q, int64_t enterpriseId)
{
    Filter filter;
    filter.values.emplace_back(enterpriseId);
    if (q.keyWords && !q.keyWords->empty()) {
        filter.sql += " AND (INSTR(d.driver_name,?) OR INSTR(d.telephone,?) OR INSTR(d.driving_license,?)"
                      " OR INSTR(d.shorthand_code,?) OR INSTR(d.create_user_name,?))";
        filter.values.insert(filter.values.end(), 5, *q.keyWords);
    }
    if (q.driverName && !q.driverName->empty()) {
        filter.sql += " AND (INSTR(d.driver_name,?) OR INSTR(d.telephone,?))";
        filter.values.insert(filter.values.end(), 2, *q.driverName);
    }
    if (q.drivingLicense && !q.drivingLicense->empty()) filter.add(" AND INSTR(d.driving_license,?)", *q.drivingLicense);
    if (q.shorthandCode && !q.shorthandCode->empty()) filter.add(" AND INSTR(d.shorthand_code,?)", *q.shorthandCode);
    if (q.createUserName && !q.createUserName->empty()) filter.add(" AND INSTR(d.create_user_name,?)", *q.createUserName);
    if (q.businessMode.getValue(0)) filter.add(" AND d.business_mode=?", int64_t(*q.businessMode));
    if (q.status.getValue(0)) filter.add(" AND d.status=?", int64_t(*q.status));
    if (q.auditStatus.getValue(0)) filter.add(" AND d.audit_status=?", int64_t(*q.auditStatus));
    if (q.createUserType.getValue(0)) filter.add(" AND d.create_user_type=?", int64_t(*q.createUserType));
    if (q.createStartTime && !q.createStartTime->empty()) filter.add(" AND DATE(d.create_time)>=?", *q.createStartTime);
    if (q.createEndTime && !q.createEndTime->empty()) filter.add(" AND DATE(d.create_time)<=?", *q.createEndTime);
    if (q.idCardStartTime && !q.idCardStartTime->empty()) filter.add(" AND DATE(d.id_card_effective_end_date)>=?", *q.idCardStartTime);
    if (q.idCardEndTime && !q.idCardEndTime->empty()) filter.add(" AND DATE(d.id_card_effective_end_date)<=?", *q.idCardEndTime);
    if (q.birthdayStartTime && !q.birthdayStartTime->empty()) filter.add(" AND DATE(d.birthday)>=?", *q.birthdayStartTime);
    if (q.birthdayEndTime && !q.birthdayEndTime->empty()) filter.add(" AND DATE(d.birthday)<=?", *q.birthdayEndTime);
    return filter;
}

DriverListDTO::Wrapper mapDriverList(sql::ResultSet& row)
{
    auto dto = DriverListDTO::createShared();
    dto->driverId = readInt64(row, "driver_id");
    dto->enterpriseName = readString(row, "enterprise_name");
    dto->driverName = readString(row, "driver_name");
    dto->telephone = readString(row, "telephone");
    dto->drivingLicense = readString(row, "driving_license");
    dto->shorthandCode = readString(row, "shorthand_code");
    dto->businessMode = readInt32(row, "business_mode");
    dto->vehicleClass = readInt32(row, "vehicle_class");
    dto->auditStatus = readInt32(row, "audit_status");
    dto->status = readInt32(row, "status");
    dto->managerName = readString(row, "manager_name");
    dto->createUserName = readString(row, "create_user_name");
    dto->createTime = readString(row, "create_time");
    return dto;
}

DriverDetailDTO::Wrapper mapDriverDetail(sql::ResultSet& row)
{
    auto dto = DriverDetailDTO::createShared();
    dto->driverName = readString(row, "driver_name");
    dto->telephone = readString(row, "telephone");
    dto->drivingLicense = readString(row, "driving_license");
    dto->shorthandCode = readString(row, "shorthand_code");
    dto->businessMode = readInt32(row, "business_mode");
    dto->emergencyContactName = readString(row, "emergency_contact_name");
    dto->emergencyContactPhone = readString(row, "emergency_contact_phone");
    dto->homeAddress = readString(row, "home_address");
    dto->photo = readString(row, "photo");
    dto->national = readString(row, "national");
    dto->gender = readInt32(row, "gender");
    dto->birthday = readString(row, "birthday");
    dto->idCardFrontPic = readString(row, "id_card_front_pic");
    dto->idCardBackPic = readString(row, "id_card_back_pic");
    dto->issue = readString(row, "issue");
    dto->idCardEndlessFlag = readBoolean(row, "id_card_endless_flag");
    dto->idCardEffectiveStartDate = readString(row, "id_card_effective_start_date");
    dto->idCardEffectiveEndDate = readString(row, "id_card_effective_end_date");
    dto->drivingLicenseNo = readString(row, "driving_license_no");
    dto->drivingLicenseFrontPic = readString(row, "driving_license_front_pic");
    dto->drivingLicenseBackPic = readString(row, "driving_license_back_pic");
    dto->licenseFirstGetDate = readString(row, "license_first_get_date");
    dto->validPeriodFrom = readString(row, "valid_period_from");
    dto->validPeriodTo = readString(row, "valid_period_to");
    dto->drivingLicenseEndlessFlag = readBoolean(row, "driving_license_endless_flag");
    dto->vehicleClass = readInt32(row, "vehicle_class");
    dto->issuingOrganizations = readString(row, "issuing_organizations");
    dto->qualificationCertificatePic = readString(row, "qualification_certificate_pic");
    dto->qualificationCertificate = readString(row, "qualification_certificate");
    dto->qualificationCertificateStartDate = readString(row, "qualification_certificate_start_date");
    dto->qualificationCertificateEndDate = readString(row, "qualification_certificate_end_date");
    dto->remark = readString(row, "remark");
    dto->managerId = readInt64(row, "manager_id");
    dto->driverId = readInt64(row, "driver_id");
    dto->enterpriseName = readString(row, "enterprise_name");
    dto->auditStatus = readInt32(row, "audit_status");
    dto->status = readInt32(row, "status");
    dto->managerName = readString(row, "manager_name");
    dto->createUserName = readString(row, "create_user_name");
    dto->createTime = readString(row, "create_time");
    return dto;
}

DriverBankDTO::Wrapper mapDriverBank(sql::ResultSet& row)
{
    auto dto = DriverBankDTO::createShared();
    dto->bankId = readInt64(row, "bank_id");
    dto->bankType = readString(row, "bank_type");
    dto->bankBranchName = readString(row, "bank_branch_name");
    dto->accountName = readString(row, "account_name");
    dto->bankAccount = readString(row, "bank_account");
    dto->bankCardFrontAttachment = readString(row, "bank_card_front_attachment");
    dto->taxpayerFlag = readBoolean(row, "taxpayer_flag");
    dto->defaultFlag = readBoolean(row, "default_flag");
    return dto;
}

DriverTaxRegisterDTO::Wrapper mapDriverTaxRegister(sql::ResultSet& row)
{
    auto dto = DriverTaxRegisterDTO::createShared();
    dto->name = readString(row, "name");
    dto->idCard = readString(row, "id_card");
    dto->phone = readString(row, "phone");
    dto->address = readString(row, "address");
    dto->idCardFrontAttachment = readString(row, "id_card_front_attachment");
    return dto;
}

void loadVehicles(platformdb::Connection& db, int64_t enterpriseId,
                  const std::map<int64_t, oatpp::List<DriverVehicleDTO::Wrapper>>& byDriver)
{
    if (byDriver.empty()) return;
    Values values{enterpriseId};
    std::string marks;
    for (const auto& entry : byDriver) {
        marks += marks.empty() ? "?" : ",?";
        values.emplace_back(entry.first);
    }
    auto rows = db.query("SELECT dv.driver_id,v.vehicle_id,v.vehicle_number FROM t_driver_vehicle dv"
                         " JOIN t_vehicle v ON v.vehicle_id=dv.vehicle_id AND v.deleted_flag=0"
                         " WHERE v.enterprise_id=? AND dv.driver_id IN (" + marks + ") ORDER BY dv.driver_vehicle_id", values);
    while (rows.result->next()) {
        auto link = DriverVehicleDTO::createShared();
        link->driverId = rows.result->getInt64("driver_id");
        link->vehicleId = rows.result->getInt64("vehicle_id");
        link->vehicleNumber = readString(*rows.result, "vehicle_number");
        byDriver.at(*link->driverId)->push_back(link);
    }
}

int64_t allocateId(platformdb::Connection& db)
{
    auto rows = db.query("SELECT UUID_SHORT() AS id", {});
    const auto id = rows.result->next() ? rows.result->getUInt64("id") : 0;
    if (!id || id > INT64_MAX) throw std::runtime_error("Cannot allocate an ID");
    return static_cast<int64_t>(id);
}

// Omit absent form properties so MySQL can apply column defaults.
struct InsertRow {
    std::string columns;
    std::string marks;
    Values values;

    void put(const char* column, Value value)
    {
        if (!columns.empty()) { columns += ","; marks += ","; }
        columns += column;
        marks += "?";
        values.emplace_back(std::move(value));
    }

    void optional(const char* column, const oatpp::String& value)
    {
        if (value && !value->empty()) put(column, *value);
    }

    template<typename T>
    void optional(const char* column, const T& value)
    {
        if (value.get()) put(column, int64_t(*value));
    }

    void audit(const PayloadDTO& actor, int64_t userId)
    {
        put("create_user_id", userId);
        put("create_user_name", actor.getUsername());
        put("create_user_type", int64_t(actor.getUserType()));
        put("create_user_type_desc", actor.getUserTypeDesc());
    }

    void save(platformdb::Connection& db, const char* table)
    {
        db.insert(std::string("INSERT INTO ") + table + " (" + columns + ") VALUES (" + marks + ")", values);
    }
};
} // namespace

DriverPageDTO::Wrapper DriverManagementDAO::selectPage(const DriverQuery::Wrapper& query, int64_t enterpriseId)
{
    platformdb::Connection db;
    db.begin();
    auto filter = driverFilter(*query.get(), enterpriseId);
    auto page = DriverPageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->rows = oatpp::List<DriverListDTO::Wrapper>::createShared();
    {
        auto count = db.query("SELECT COUNT(*) FROM t_driver d" + filter.sql, filter.values);
        count.result->next();
        page->total = count.result->getInt64(1);
    }
    page->calcPages();
    if (*query->pageIndex <= static_cast<uint64_t>(*page->pages)) {
        filter.values.emplace_back(int64_t(*query->pageSize));
        filter.values.emplace_back(int64_t((*query->pageIndex - 1) * *query->pageSize));
        std::map<int64_t, oatpp::List<DriverVehicleDTO::Wrapper>> byDriver;
        auto rows = db.query("SELECT " + DRIVER_COLUMNS + DRIVER_JOINS + filter.sql +
                             " ORDER BY d.create_time DESC,d.driver_id DESC LIMIT ? OFFSET ?", filter.values);
        while (rows.result->next()) {
            auto item = mapDriverList(*rows.result);
            item->driverVehicleList = oatpp::List<DriverVehicleDTO::Wrapper>::createShared();
            byDriver.emplace(*item->driverId, item->driverVehicleList);
            page->rows->push_back(item);
        }
        loadVehicles(db, enterpriseId, byDriver);
    }
    db.commit();
    return page;
}

DriverDetailDTO::Wrapper DriverManagementDAO::selectById(int64_t driverId, int64_t enterpriseId)
{
    platformdb::Connection db;
    db.begin();
    auto rows = db.query("SELECT " + DRIVER_COLUMNS + DRIVER_JOINS +
                         " WHERE d.driver_id=? AND d.enterprise_id=? AND d.deleted_flag=0", {driverId, enterpriseId});
    if (!rows.result->next()) return nullptr;
    auto dto = mapDriverDetail(*rows.result);
    dto->bankList = oatpp::List<DriverBankDTO::Wrapper>::createShared();
    auto banks = db.query("SELECT * FROM t_driver_bank WHERE driver_id=? AND deleted_flag=0 ORDER BY default_flag DESC,bank_id", {driverId});
    while (banks.result->next()) dto->bankList->push_back(mapDriverBank(*banks.result));
    auto tax = db.query("SELECT * FROM t_driver_tax_register WHERE driver_id=? ORDER BY update_time DESC,bank_id DESC LIMIT 1", {driverId});
    if (tax.result->next()) dto->taxRegister = mapDriverTaxRegister(*tax.result);
    dto->driverVehicleList = oatpp::List<DriverVehicleDTO::Wrapper>::createShared();
    loadVehicles(db, enterpriseId, {{driverId, dto->driverVehicleList}});
    db.commit();
    return dto;
}

AddDriverResult DriverManagementDAO::insertDriver(const DriverAddDTO::Wrapper& dto, const PayloadDTO& actor, int64_t userId,
                                                int64_t* createdDriverId)
{
    platformdb::Connection db;
    db.begin();
    const auto enterpriseId = actor.getEnterpriseId();
    // Serialize the duplicate check for concurrent inserts in this enterprise.
    auto enterprise = db.query("SELECT enterprise_id FROM t_oa_enterprise WHERE enterprise_id=? AND deleted_flag=0 FOR UPDATE", {enterpriseId});
    if (!enterprise.result->next()) return AddDriverResult::InvalidEnterprise;
    auto existing = db.query("SELECT driver_id FROM t_driver WHERE enterprise_id=? AND telephone=? AND deleted_flag=0 LIMIT 1", {enterpriseId, *dto->telephone});
    if (existing.result->next()) return AddDriverResult::DuplicatePhone;
    if (dto->managerId.get()) {
        auto manager = db.query("SELECT employee_id FROM t_employee WHERE employee_id=? AND enterprise_id=? AND deleted_flag=0 FOR UPDATE",
                                {int64_t(*dto->managerId), enterpriseId});
        if (!manager.result->next()) return AddDriverResult::InvalidManager;
    }

    const auto driverId = allocateId(db);
    InsertRow driver;
    driver.put("driver_id", driverId);
    driver.put("enterprise_id", enterpriseId);
    driver.audit(actor, userId);
    driver.optional("driver_name", dto->driverName);
    driver.optional("telephone", dto->telephone);
    driver.optional("driving_license", dto->drivingLicense);
    driver.optional("shorthand_code", dto->shorthandCode);
    driver.optional("business_mode", dto->businessMode);
    driver.optional("emergency_contact_name", dto->emergencyContactName);
    driver.optional("emergency_contact_phone", dto->emergencyContactPhone);
    driver.optional("home_address", dto->homeAddress);
    driver.optional("photo", dto->photo);
    driver.optional("national", dto->national);
    driver.optional("gender", dto->gender);
    driver.optional("birthday", dto->birthday);
    driver.optional("id_card_front_pic", dto->idCardFrontPic);
    driver.optional("id_card_back_pic", dto->idCardBackPic);
    driver.optional("issue", dto->issue);
    driver.optional("id_card_endless_flag", dto->idCardEndlessFlag);
    driver.optional("id_card_effective_start_date", dto->idCardEffectiveStartDate);
    driver.optional("id_card_effective_end_date", dto->idCardEffectiveEndDate);
    driver.optional("driving_license_no", dto->drivingLicenseNo);
    driver.optional("driving_license_front_pic", dto->drivingLicenseFrontPic);
    driver.optional("driving_license_back_pic", dto->drivingLicenseBackPic);
    driver.optional("license_first_get_date", dto->licenseFirstGetDate);
    driver.optional("valid_period_from", dto->validPeriodFrom);
    driver.optional("valid_period_to", dto->validPeriodTo);
    driver.optional("driving_license_endless_flag", dto->drivingLicenseEndlessFlag);
    driver.optional("vehicle_class", dto->vehicleClass);
    driver.optional("issuing_organizations", dto->issuingOrganizations);
    driver.optional("qualification_certificate_pic", dto->qualificationCertificatePic);
    driver.optional("qualification_certificate", dto->qualificationCertificate);
    driver.optional("qualification_certificate_start_date", dto->qualificationCertificateStartDate);
    driver.optional("qualification_certificate_end_date", dto->qualificationCertificateEndDate);
    driver.optional("remark", dto->remark);
    driver.optional("manager_id", dto->managerId);
    driver.save(db, "t_driver");

    if (dto->vehicleIdList) {
        for (const auto& vehicleId : *dto->vehicleIdList.get()) {
            auto vehicle = db.query("SELECT vehicle_id FROM t_vehicle WHERE vehicle_id=? AND enterprise_id=? AND deleted_flag=0 FOR UPDATE",
                                    {int64_t(*vehicleId), enterpriseId});
            if (!vehicle.result->next()) return AddDriverResult::InvalidVehicle;
            db.insert("INSERT INTO t_driver_vehicle (driver_vehicle_id,driver_id,vehicle_id) VALUES (?,?,?)",
                      {allocateId(db), driverId, int64_t(*vehicleId)});
        }
    }
    if (dto->bankList) {
        for (const auto& card : *dto->bankList.get()) {
            auto names = db.query("SELECT v.value_name FROM t_dict_value v JOIN t_dict_key k ON k.dict_key_id=v.dict_key_id"
                                  " WHERE k.key_code='BANK-TYPE' AND k.deleted_flag=0 AND v.value_code=? AND v.deleted_flag=0 LIMIT 1", {*card->bankType});
            if (!names.result->next()) return AddDriverResult::InvalidBank;
            InsertRow bank;
            bank.put("driver_id", driverId);
            bank.put("bank_id", allocateId(db));
            bank.put("bank_name", names.result->getString(1).asStdString());
            bank.audit(actor, userId);
            bank.optional("bank_type", card->bankType);
            bank.optional("bank_branch_name", card->bankBranchName);
            bank.optional("account_name", card->accountName);
            bank.optional("bank_account", card->bankAccount);
            bank.optional("bank_card_front_attachment", card->bankCardFrontAttachment);
            bank.optional("taxpayer_flag", card->taxpayerFlag);
            bank.optional("default_flag", card->defaultFlag);
            bank.save(db, "t_driver_bank");
        }
    }
    if (dto->taxRegister) {
        InsertRow tax;
        tax.put("bank_id", allocateId(db));
        tax.put("driver_id", driverId);
        tax.optional("name", dto->taxRegister->name);
        tax.optional("id_card", dto->taxRegister->idCard);
        tax.optional("phone", dto->taxRegister->phone);
        tax.optional("address", dto->taxRegister->address);
        tax.optional("id_card_front_attachment", dto->taxRegister->idCardFrontAttachment);
        tax.save(db, "t_driver_tax_register");
    }
    db.commit();
    if (createdDriverId) *createdDriverId = driverId;
    return AddDriverResult::Created;
}
