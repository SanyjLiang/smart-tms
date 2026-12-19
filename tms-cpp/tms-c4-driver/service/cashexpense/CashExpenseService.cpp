/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/29 10:00:00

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
#include "CashExpenseService.h"
#include "dao/cashexpense/CashExpenseDAO.h"
#include "domain/do/car-cost/CarCostCashPayDO.h"
#include "domain/do/car-cost/CarCostTabulationDO.h"
#include "TransactionManager.h"
#include "SimpleDateTimeFormat.h"

#include <atomic>
#include <chrono>
#include <stdexcept>

namespace {
    // Constant enterprise id used until the login information provides one.
    const int64_t DEFAULT_ENTERPRISE_ID = 1;
    // Cost type of the cash category in t_car_cost_category.
    const int CASH_CATEGORY_TYPE = 10;
    // Module type of the cash pay record in t_car_cost_tabulation.
    const int CASH_PAY_MODULE_TYPE = 3;
    // Initial audit status of a new cash expense.
    const int AUDIT_STATUS_PENDING = 1;
    // Creator type and description for records created by a driver.
    const int CREATE_USER_TYPE_DRIVER = 2;
    const char* CREATE_USER_TYPE_DESC_DRIVER = u8"\u53f8\u673a";

    // Generate a positive int64 id from the system time and a process-local sequence.
    int64_t nextId()
    {
        static std::atomic<int64_t> sequence{ 0 };
        const int64_t millis = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        const int64_t tail = sequence.fetch_add(1) & 0xFFFFF;
        return (millis << 20) | tail;
    }

    // Parse a required positive numeric id, throwing when the value is missing or invalid.
    int64_t parseRequiredId(const oatpp::String& value, const char* fieldName)
    {
        if (!value || value->empty())
            throw std::invalid_argument(std::string(fieldName) + " invalidate.");
        const std::string text = value.getValue("");
        size_t position = 0;
        int64_t result = 0;
        try {
            result = std::stoll(text, &position);
        } catch (...) {
            throw std::invalid_argument(std::string(fieldName) + " invalidate.");
        }
        if (position != text.size() || result <= 0)
            throw std::invalid_argument(std::string(fieldName) + " invalidate.");
        return result;
    }

    // Parse an optional numeric id, returning 0 when the value is empty.
    int64_t parseOptionalId(const oatpp::String& value, const char* fieldName)
    {
        if (!value || value->empty())
            return 0;
        return parseRequiredId(value, fieldName);
    }

    // Take the date part of a datetime text.
    std::string toDatePart(const std::string& dateTime)
    {
        return dateTime.size() >= 10 ? dateTime.substr(0, 10) : dateTime;
    }

    // Convert one joined query row into the response DTO.
    CashExpenseDTO::Wrapper toDTO(const PtrCashExpenseViewDO& row)
    {
        auto dto = CashExpenseDTO::createShared();
        dto->cashpayId = row->getCashPayId() != 0 ? std::to_string(row->getCashPayId()) : "";
        dto->tabulationId = std::to_string(row->getTabulationId());
        dto->waybillId = row->getWaybillId() > 0 ? std::to_string(row->getWaybillId()) : "";
        dto->driverId = std::to_string(row->getDriverId());
        dto->vehicleId = std::to_string(row->getVehicleId());
        dto->costCategoryId = row->getCategoryId() > 0 ? std::to_string(row->getCategoryId()) : "";
        dto->amount = row->getAmount();
        dto->costDate = toDatePart(row->getCostTime());
        dto->remark = row->getRemark();
        dto->attachment = row->getAttachment();
        dto->categoryName = row->getCategoryName();
        dto->auditStatus = row->getAuditStatus();
        dto->moduleType = row->getModuleType();
        dto->moduleId = row->getModuleId() != 0 ? std::to_string(row->getModuleId()) : "";
        dto->payee = row->getPayee();
        dto->createTime = row->getCreateTime();
        return dto;
    }
}

CashExpensePageDTO::Wrapper CashExpenseService::listAll(const CashExpenseQuery::Wrapper& query)
{
    auto pages = CashExpensePageDTO::createShared();
    pages->pageIndex = query->pageIndex.getValue(1);
    pages->pageSize = query->pageSize.getValue(10);

    CashExpenseDAO dao;
    const uint64_t total = dao.count(query);
    pages->total = static_cast<int64_t>(total);
    pages->calcPages();
    if (total == 0)
        return pages;

    for (auto& row : dao.selectWithPage(query))
        pages->addData(toDTO(row));
    return pages;
}

CashExpenseDTO::Wrapper CashExpenseService::getById(const std::string& id)
{
    size_t position = 0;
    int64_t tabulationId = 0;
    try {
        tabulationId = std::stoll(id, &position);
    } catch (...) {
        throw std::invalid_argument("id invalidate.");
    }
    if (position != id.size() || tabulationId <= 0)
        throw std::invalid_argument("id invalidate.");

    CashExpenseDAO dao;
    auto row = dao.selectById(tabulationId);
    if (!row)
        return nullptr;
    return toDTO(row);
}

CashExpenseDTO::Wrapper CashExpenseService::addCash(const CashExpenseAddDTO::Wrapper& dto,
                                                    int64_t createUserId,
                                                    const std::string& createUserName)
{
    if (!dto)
        throw std::invalid_argument("dto invalidate.");

    const int64_t driverId = parseRequiredId(dto->driverId, "driverId");
    const int64_t vehicleId = parseRequiredId(dto->vehicleId, "vehicleId");
    const int64_t categoryId = parseRequiredId(dto->costCategoryId, "costCategoryId");
    const int64_t waybillId = parseOptionalId(dto->waybillId, "waybillId");

    CashExpenseDAO dao;
    auto category = dao.selectCategoryById(categoryId);
    if (!category || category->getCostType() != CASH_CATEGORY_TYPE)
        throw std::invalid_argument("costCategoryId invalidate.");

    const int64_t cashPayId = nextId();
    const int64_t tabulationId = nextId();
    const std::string now = SimpleDateTimeFormat::format();
    const std::string costTime = (dto->costDate && !dto->costDate->empty())
        ? dto->costDate.getValue("") + " 00:00:00"
        : now;

    CarCostCashPayDO cashPay;
    cashPay.setCashPayId(cashPayId);
    cashPay.setEnterpriseId(DEFAULT_ENTERPRISE_ID);
    if (waybillId > 0)
        cashPay.setWaybillId(waybillId);
    cashPay.setDriverId(driverId);
    cashPay.setVehicleId(vehicleId);
    cashPay.setCategoryId(categoryId);
    cashPay.setCostType(CASH_CATEGORY_TYPE);
    cashPay.setCategoryName(category->getCategoryName());
    cashPay.setPayMode(1);
    cashPay.setAmount(dto->amount.getValue(0));
    if (dto->attachment && !dto->attachment->empty())
        cashPay.setAttachment(dto->attachment.getValue(""));
    if (dto->remark && !dto->remark->empty())
        cashPay.setRemark(dto->remark.getValue(""));
    cashPay.setAuditStatus(AUDIT_STATUS_PENDING);
    cashPay.setCreateUserId(createUserId);
    cashPay.setCreateUserName(createUserName);
    cashPay.setCreateUserType(CREATE_USER_TYPE_DRIVER);
    cashPay.setCreateUserTypeDesc(CREATE_USER_TYPE_DESC_DRIVER);
    cashPay.setCreateTime(costTime);

    CarCostTabulationDO tabulation;
    tabulation.setTabulationId(tabulationId);
    tabulation.setEnterpriseId(DEFAULT_ENTERPRISE_ID);
    if (waybillId > 0)
        tabulation.setWaybillId(waybillId);
    tabulation.setModuleId(cashPayId);
    tabulation.setModuleType(CASH_PAY_MODULE_TYPE);
    tabulation.setAmount(dto->amount.getValue(0));
    tabulation.setAuditStatus(AUDIT_STATUS_PENDING);
    tabulation.setDriverId(driverId);
    tabulation.setVehicleId(vehicleId);
    tabulation.setCategoryId(categoryId);
    tabulation.setCreateUserType(CREATE_USER_TYPE_DRIVER);
    tabulation.setCreateUserTypeDesc(CREATE_USER_TYPE_DESC_DRIVER);
    tabulation.setCreateTime(now);

    TransactionManager transaction(&dao);
    try {
        if (dao.insert(cashPay) != 1)
            throw std::runtime_error("Insert cash pay failed.");
        if (dao.insert(tabulation) != 1)
            throw std::runtime_error("Insert cash tabulation failed.");
        transaction.commit();
    } catch (...) {
        transaction.rollback();
        throw;
    }

    auto row = dao.selectById(tabulationId);
    if (!row)
        throw std::runtime_error("Query the new cash expense failed.");
    return toDTO(row);
}

CashExpenseDTO::Wrapper CashExpenseService::modifyCash(const CashExpenseDTO::Wrapper& dto)
{
    if (!dto)
        throw std::invalid_argument("dto invalidate.");

    const int64_t tabulationIdInput = parseOptionalId(dto->tabulationId, "tabulationId");
    const int64_t cashPayIdInput = parseOptionalId(dto->cashpayId, "cashpayId");
    if (tabulationIdInput <= 0 && cashPayIdInput <= 0)
        throw std::invalid_argument("tabulationId invalidate.");

    const int64_t driverId = parseRequiredId(dto->driverId, "driverId");
    const int64_t vehicleId = parseRequiredId(dto->vehicleId, "vehicleId");
    const int64_t categoryId = parseRequiredId(dto->costCategoryId, "costCategoryId");
    const int64_t waybillId = parseOptionalId(dto->waybillId, "waybillId");

    CashExpenseDAO dao;
    auto category = dao.selectCategoryById(categoryId);
    if (!category || category->getCostType() != CASH_CATEGORY_TYPE)
        throw std::invalid_argument("costCategoryId invalidate.");

    // Locate the cash expense by the cost ledger id, or fall back to the cash pay id.
    int64_t tabulationId = tabulationIdInput;
    PtrCashExpenseViewDO existing;
    if (tabulationId > 0)
        existing = dao.selectById(tabulationId);
    if (!existing && cashPayIdInput > 0)
    {
        tabulationId = dao.selectTabulationIdByCashPayId(cashPayIdInput);
        if (tabulationId > 0)
            existing = dao.selectById(tabulationId);
    }
    if (!existing)
        return nullptr;
    const int64_t cashPayId = existing->getCashPayId();
    if (cashPayId <= 0)
        throw std::runtime_error("Cash pay detail is missing.");

    const std::string now = SimpleDateTimeFormat::format();

    // Only the business fields are overwritten; audit status and creation info stay unchanged.
    CarCostCashPayDO cashPay;
    cashPay.setCashPayId(cashPayId);
    cashPay.setWaybillId(waybillId);
    cashPay.setDriverId(driverId);
    cashPay.setVehicleId(vehicleId);
    cashPay.setCategoryId(categoryId);
    cashPay.setCostType(CASH_CATEGORY_TYPE);
    cashPay.setCategoryName(category->getCategoryName());
    cashPay.setAmount(dto->amount.getValue(0));
    cashPay.setRemark(dto->remark ? dto->remark.getValue("") : "");
    cashPay.setAttachment(dto->attachment ? dto->attachment.getValue("") : "");
    cashPay.setUpdateTime(now);

    CarCostTabulationDO tabulation;
    tabulation.setTabulationId(tabulationId);
    tabulation.setWaybillId(waybillId);
    tabulation.setDriverId(driverId);
    tabulation.setVehicleId(vehicleId);
    tabulation.setCategoryId(categoryId);
    tabulation.setAmount(dto->amount.getValue(0));
    tabulation.setUpdateTime(now);

    TransactionManager transaction(&dao);
    try {
        dao.update(cashPay);
        dao.update(tabulation);
        transaction.commit();
    } catch (...) {
        transaction.rollback();
        throw;
    }

    auto row = dao.selectById(tabulationId);
    if (!row)
        throw std::runtime_error("Query the modified cash expense failed.");
    return toDTO(row);
}
