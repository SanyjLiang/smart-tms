/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/12/01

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
#include "DriverService.h"
#include "service/ServiceException.h"
#include "dao/driver/DriverManagementDAO.h"
#include "dao/driver/DriverDAO.h"
#include "dao/driver/DriverBankDAO.h"
#include "SimpleDateTimeFormat.h"
#include <algorithm>
#include <charconv>
#include <set>

namespace {

bool parseNumber(const std::string& text, int64_t& value)
{
    if (text.empty() || text.front() < '0' || text.front() > '9') return false;
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}


// Accept calendar dates and SQL timestamps returned by detail queries.
bool validDate(const std::string& date, bool allowTime)
{
    if (date.size() != 10 && !(allowTime && date.size() == 19)) return false;
    if (date[4] != '-' || date[7] != '-') return false;
    int64_t year, month, day;
    if (!parseNumber(date.substr(0,4), year) || !parseNumber(date.substr(5,2), month) ||
        !parseNumber(date.substr(8,2), day) || year < 1000 || month < 1 || month > 12) return false;
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const int days[] = {31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (day < 1 || day > days[month - 1]) return false;
    if (date.size() == 10) return true;
    int64_t hour, minute, second;
    return (date[10] == ' ' || date[10] == 'T') && date[13] == ':' && date[16] == ':' &&
        parseNumber(date.substr(11,2), hour) && hour < 24 && parseNumber(date.substr(14,2), minute) && minute < 60 &&
        parseNumber(date.substr(17,2), second) && second < 60;
}


constexpr int MAX_SHORTHAND_LENGTH = 100;
constexpr int MAX_REMARK_LENGTH = 140;

bool isBlank(const oatpp::String& text)
{
	return !text || text->find_first_not_of(" \t\r\n") == std::string::npos;
}

// Skip continuation bytes when counting UTF-8 characters.
auto countUtf8Characters(const std::string& text)
{
	return std::count_if(text.begin(), text.end(),
		[](unsigned char byte) { return (byte & 0xC0) != 0x80; });
}

bool tooLong(const oatpp::String& value, int limit)
{
    return value && countUtf8Characters(*value) > limit;
}

bool dateRange(const oatpp::String& start, const oatpp::String& end, bool allowTime)
{
    const bool hasStart = start && !start->empty();
    const bool hasEnd = end && !end->empty();
    if ((hasStart && !validDate(*start, allowTime)) ||
        (hasEnd && !validDate(*end, allowTime))) return false;
    if (!hasStart || !hasEnd) return true;
    // Match MySQL DATETIME semantics, including date-only values at midnight.
    const auto normalize = [](const std::string& value) {
        auto result = value;
        if (result.size() == 10) result += " 00:00:00";
        else result[10] = ' ';
        return result;
    };
    return normalize(*start) <= normalize(*end);
}

oatpp::String displayName(const oatpp::String& name)
{
    if (!name || name->empty()) return name;
    size_t second = 1;
    while (second < name->size() && (static_cast<unsigned char>((*name)[second]) & 0xc0) == 0x80) ++second;
    if (second == name->size()) return name;
    size_t last = name->size() - 1;
    while (last > second && (static_cast<unsigned char>((*name)[last]) & 0xc0) == 0x80) --last;
    return name->substr(0, second) + "*" + (last > second ? name->substr(last) : "");
}


void requireEmployee(const PayloadDTO& actor)
{
    if (actor.getUserType() != 1 || actor.getEnterpriseId() <= 0)
        throw ServiceException(ServiceErrorCode::Forbidden, ZH_WORDS_GETTER("platform.employee"));
}

bool validFilter(const oatpp::Int32& value, int maximum)
{
    return value.getValue(0) >= 0 && value.getValue(0) <= maximum;
}

} // namespace

DriverPageDTO::Wrapper DriverService::listAll(const DriverQuery::Wrapper& query, const PayloadDTO& actor)
{
    requireEmployee(actor);
    if (!query || !query->pageIndex.get() || !query->pageSize.get() ||
        *query->pageIndex == 0 || *query->pageSize == 0 || *query->pageSize > 100 ||
        !validFilter(query->businessMode, 3) || !validFilter(query->status, 2) ||
        !validFilter(query->auditStatus, 3) || !validFilter(query->createUserType, 3))
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-query"));
    if (query->deletedFlag.getValue(false))
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.active-only"));
    if (!dateRange(query->createStartTime, query->createEndTime, false) ||
        !dateRange(query->idCardStartTime, query->idCardEndTime, false) ||
        !dateRange(query->birthdayStartTime, query->birthdayEndTime, false))
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-date"));

    auto page = DriverManagementDAO().selectPage(query, actor.getEnterpriseId());
    for (const auto& driver : *page->rows.get()) {
        driver->driverName = displayName(driver->driverName);
        if (driver->telephone && driver->telephone->size() >= 7)
            driver->telephone = driver->telephone->substr(0, 3) + "****" +
                                driver->telephone->substr(driver->telephone->size() - 4);
        if (driver->drivingLicense && driver->drivingLicense->size() > 4)
            driver->drivingLicense = "****" + driver->drivingLicense->substr(driver->drivingLicense->size() - 4);
    }
    return page;
}

DriverDetailDTO::Wrapper DriverService::getById(int64_t driverId, const PayloadDTO& actor)
{
    requireEmployee(actor);
    if (driverId <= 0)
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-id"));
    auto driver = DriverManagementDAO().selectById(driverId, actor.getEnterpriseId());
    if (!driver)
        throw ServiceException(ServiceErrorCode::NotFound, ZH_WORDS_GETTER("platform.driver-missing"));
    return driver;
}

int64_t DriverService::addDriver(const DriverAddDTO::Wrapper& dto, const PayloadDTO& actor)
{
    requireEmployee(actor);
    if (!dto)
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("driver.error.body"));
    auto error = validateAddDriver(dto);
    if (error)
        throw ServiceException(ServiceErrorCode::InvalidArgument, *error);

    int64_t userId;
    if (!parseNumber(actor.getId(), userId) || userId <= 0 || isBlank(actor.getUsername()))
        throw ServiceException(ServiceErrorCode::Forbidden, ZH_WORDS_GETTER("platform.employee"));

    int64_t driverId = 0;
    // The DAO performs the duplicate check and related inserts in one transaction.
    switch (DriverManagementDAO().insertDriver(dto, actor, userId, &driverId)) {
    case AddDriverResult::InvalidEnterprise:
        throw ServiceException(ServiceErrorCode::Forbidden, ZH_WORDS_GETTER("platform.employee"));
    case AddDriverResult::DuplicatePhone:
        throw ServiceException(ServiceErrorCode::Conflict, ZH_WORDS_GETTER("platform.duplicate-phone"));
    case AddDriverResult::InvalidVehicle:
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-vehicle"));
    case AddDriverResult::InvalidManager:
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-manager"));
    case AddDriverResult::InvalidBank:
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-bank"));
    case AddDriverResult::Created:
        return driverId;
    }
    throw std::runtime_error("Unexpected driver persistence result");
}

oatpp::String DriverService::validateAddDriver(const DriverAddDTO::Wrapper& dto)
{
	// Driver name and phone are required; whitespace-only input is treated as empty.
	if (isBlank(dto->driverName))
	{
		return ZH_WORDS_GETTER("driver.error.driver-name");
	}
	if (isBlank(dto->telephone))
	{
		return ZH_WORDS_GETTER("driver.error.telephone");
	}
	if (!dto->businessMode || dto->businessMode < 1 || dto->businessMode > 3)
	{
		return ZH_WORDS_GETTER("driver.error.business-mode");
	}
	if (isBlank(dto->shorthandCode))
	{
		return ZH_WORDS_GETTER("driver.error.shorthand-code");
	}
	if (dto->shorthandCode && countUtf8Characters(*dto->shorthandCode.get()) > MAX_SHORTHAND_LENGTH)
	{
		return ZH_WORDS_GETTER("driver.error.shorthand-length");
	}
	if (dto->remark && countUtf8Characters(*dto->remark.get()) > MAX_REMARK_LENGTH)
	{
		return ZH_WORDS_GETTER("driver.error.remark-length");
	}
    if (dto->managerId.get() && *dto->managerId <= 0) return ZH_WORDS_GETTER("platform.invalid-manager");
    if (dto->gender.get() && (*dto->gender < 0 || *dto->gender > 1)) return ZH_WORDS_GETTER("platform.invalid-form");
    // VehicleClassEnum in the reference system defines A1 through D as 1 through 11.
    if (dto->vehicleClass.get() && (*dto->vehicleClass < 1 || *dto->vehicleClass > 11))
        return ZH_WORDS_GETTER("platform.invalid-form");
    if (tooLong(dto->driverName, 100) ||
        tooLong(dto->telephone, 100) ||
        tooLong(dto->drivingLicense, 100) ||
        tooLong(dto->emergencyContactName, 100) ||
        tooLong(dto->emergencyContactPhone, 100) ||
        tooLong(dto->homeAddress, 200) ||
        tooLong(dto->photo, 200) ||
        tooLong(dto->national, 255) ||
        tooLong(dto->idCardFrontPic, 255) ||
        tooLong(dto->idCardBackPic, 255) ||
        tooLong(dto->issue, 255) ||
        tooLong(dto->drivingLicenseNo, 100) ||
        tooLong(dto->drivingLicenseFrontPic, 255) ||
        tooLong(dto->drivingLicenseBackPic, 255) ||
        tooLong(dto->issuingOrganizations, 100) ||
        tooLong(dto->qualificationCertificatePic, 255) ||
        tooLong(dto->qualificationCertificate, 255))
        return ZH_WORDS_GETTER("platform.field-length");
    if (!dateRange(dto->idCardEffectiveStartDate, dto->idCardEffectiveEndDate, true) ||
        !dateRange(dto->validPeriodFrom, dto->validPeriodTo, true) ||
        !dateRange(dto->qualificationCertificateStartDate, dto->qualificationCertificateEndDate, true) ||
        !dateRange(dto->birthday, nullptr, true) || !dateRange(dto->licenseFirstGetDate, nullptr, true))
        return ZH_WORDS_GETTER("platform.invalid-date");
    if (dto->vehicleIdList) {
        std::set<int64_t> ids;
        for (const auto& id : *dto->vehicleIdList.get()) {
            if (!id.get() || *id <= 0 || !ids.insert(*id).second) return ZH_WORDS_GETTER("platform.invalid-vehicle");
        }
    }
    if (dto->bankList) {
        if (dto->bankList->size() > 50) return ZH_WORDS_GETTER("platform.invalid-bank");
        bool hasDefault = false;
        for (const auto& card : *dto->bankList.get()) {
            if (!card || isBlank(card->bankType) || isBlank(card->bankBranchName) ||
                isBlank(card->accountName) || isBlank(card->bankAccount) ||
                tooLong(card->bankType, 50) ||
                tooLong(card->bankBranchName, 100) ||
                tooLong(card->accountName, 100) ||
                tooLong(card->bankAccount, 100) ||
                tooLong(card->bankCardFrontAttachment, 200) ||
                (hasDefault && card->defaultFlag.getValue(false))) return ZH_WORDS_GETTER("platform.invalid-bank");
            hasDefault = hasDefault || card->defaultFlag.getValue(false);
        }
    }
    const auto& tax = dto->taxRegister;
    if (tax && (tooLong(tax->name, 50) ||
        tooLong(tax->idCard, 100) ||
        tooLong(tax->phone, 50) ||
        tooLong(tax->address, 200) ||
        tooLong(tax->idCardFrontAttachment, 200)))
        return ZH_WORDS_GETTER("platform.field-length");
    return nullptr;
}

namespace {

    // PayloadDTO::getId() is a string, while update_user_id is a bigint.
    int64_t toUserId(const PayloadDTO& payload)
    {
        if(payload.getId().empty())
            return 0;
        try
        {
            return std::stoll(payload.getId());
        }
        catch(...)
        {
            return 0;
        }
    }

    std::string toText(const oatpp::String& value)
    {
        return value ? value.getValue("") : std::string();
    }

} // namespace

std::string DriverService::auditDriver(const DriverAuditDTO::Wrapper& dto ,
    const PayloadDTO& payload)
{
    if(!dto || !dto->driverId || dto->driverId <= 0)
    {
        return ZH_WORDS_GETTER("driver.error.driver-id");
    }

    const int32_t status = dto->auditStatus ? dto->auditStatus.getValue(0) : 0;
    if(status != 2 && status != 3)
    {
        return ZH_WORDS_GETTER("driver.error.audit-status");
    }

    if(status == 3 &&
        toText(dto->auditRemark).find_first_not_of(" \t\r\n") == std::string::npos)
    {
        return ZH_WORDS_GETTER("driver.error.audit-remark");
    }

    DriverDAO dao;

    // 该司机必须存在、属于当前企业，且未被删除。
    auto existing = dao.selectById(dto->driverId.getValue(0));
    if(!existing || existing->getEnterpriseId() != payload.getEnterpriseId())
    {
        return ZH_WORDS_GETTER("driver.error.not-exist");
    }

    // 只有待审核司机才可接受核查。
    if(existing->getAuditStatus() != 1)
    {
        return ZH_WORDS_GETTER("driver.error.audit-state");
    }

    // 仅更新审计字段以及操作人。
    DriverDO data;
    data.setDriverId(dto->driverId.getValue(0));
    data.setAuditStatus(status);
    data.setAuditRemark(toText(dto->auditRemark));
    data.setUpdateUserId(toUserId(payload));
    data.setUpdateTime(SimpleDateTimeFormat::format());

    // 在 WHERE 条件中再次校验 audit_status，避免两个并发请求同时执行成功。
    const std::string where =
        "driver_id = " + std::to_string(dto->driverId.getValue(0)) +
        " AND enterprise_id = " + std::to_string(payload.getEnterpriseId()) +
        " AND deleted_flag = 0 AND audit_status = 1";

    if(dao.update(data , where) != 1)
    {
        return ZH_WORDS_GETTER("driver.error.audit-state");
    }

    return "";
}

std::string DriverService::modifyDriver(const DriverDTO::Wrapper& dto ,
    const PayloadDTO& payload)
{
    if(!dto || !dto->driverId || dto->driverId <= 0)
    {
        return ZH_WORDS_GETTER("driver.error.driver-id");
    }

    if(!dto->businessMode || dto->businessMode < 1 || dto->businessMode > 3)
    {
        return ZH_WORDS_GETTER("driver.error.business-mode");
    }

    DriverDAO dao;

    // 1. The driver must exist and belong to the current enterprise.
    auto existing = dao.selectById(dto->driverId.getValue(0));
    if(!existing || existing->getEnterpriseId() != payload.getEnterpriseId())
    {
        return ZH_WORDS_GETTER("driver.error.not-exist");
    }

    // 2. The phone must be unique in this enterprise, excluding the current driver.
    const std::string telephone = toText(dto->telephone);
    if(dao.countByPhone(payload.getEnterpriseId() ,
        telephone ,
        dto->driverId.getValue(0)) > 0)
    {
        return ZH_WORDS_GETTER("driver.error.telephone-exists");
    }

    // 3. Only assign editable fields. Null optional fields keep the old value.
    DriverDO data;
    data.setDriverId(dto->driverId.getValue(0));
    data.setDriverName(toText(dto->driverName));
    data.setTelephone(telephone);
    data.setBusinessMode(dto->businessMode.getValue(0));
    data.setShorthandCode(toText(dto->shorthandCode));

    if(dto->vehicleClass)
    {
        data.setVehicleClass(toText(dto->vehicleClass));
    }

    // 4. Any modification sends the driver back to pending review.
    data.setAuditStatus(1);
    data.setUpdateUserId(toUserId(payload));
    data.setUpdateTime(SimpleDateTimeFormat::format());

    if(dao.update(data) != 1)
    {
        return ZH_WORDS_GETTER("driver.error.update-failed");
    }

    return "";
}

std::string DriverService::removeDriver(int64_t driverId ,
    const PayloadDTO& payload)
{
    if(driverId <= 0)
    {
        return ZH_WORDS_GETTER("driver.error.driver-id");
    }

    DriverDAO driverDAO;

    // 1. The driver must exist, belong to the current enterprise, and not be deleted.
    auto existing = driverDAO.selectById(driverId);
    if(!existing || existing->getEnterpriseId() != payload.getEnterpriseId())
    {
        return ZH_WORDS_GETTER("driver.error.not-exist");
    }

    // 2. A driver with active waybills cannot be deleted.
    if(driverDAO.countActiveWaybills(driverId , payload.getEnterpriseId()) > 0)
    {
        return ZH_WORDS_GETTER("driver.error.has-waybill");
    }

    // 3. Driver and bank cards must be soft deleted in one transaction.
    DriverBankDAO bankDAO;
    bankDAO.setSqlSession(driverDAO.getSqlSession());
    bankDAO.setAutoRelease(false);

    auto session = driverDAO.getSqlSession();
    session->beginTransaction();

    try
    {
        const std::string now = SimpleDateTimeFormat::format();

        DriverDO driverUpdate;
        driverUpdate.setDriverId(driverId);
        driverUpdate.setDeletedFlag(1);
        driverUpdate.setUpdateUserId(toUserId(payload));
        driverUpdate.setUpdateTime(now);

        const std::string driverWhere =
            "driver_id = " + std::to_string(driverId) +
            " AND enterprise_id = " + std::to_string(payload.getEnterpriseId()) +
            " AND deleted_flag = 0";

        if(driverDAO.update(driverUpdate , driverWhere) != 1)
        {
            session->rollbackTransaction();
            return ZH_WORDS_GETTER("driver.error.not-exist");
        }

        DriverBankDO bankUpdate;
        bankUpdate.setDeletedFlag(1);
        bankUpdate.setUpdateTime(now);

        const std::string bankWhere =
            "driver_id = " + std::to_string(driverId) +
            " AND deleted_flag = 0";

        // Zero rows is fine: the driver may have no bank card.
        bankDAO.update(bankUpdate , bankWhere);

        session->commitTransaction();
    }
    catch(...)
    {
        session->rollbackTransaction();
        return ZH_WORDS_GETTER("driver.error.remove-failed");
    }

    return "";
}
