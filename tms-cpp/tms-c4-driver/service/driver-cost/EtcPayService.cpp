/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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
#include "EtcPayService.h"
#include "id/SnowFlake.h"
#include <limits>

namespace
{
    constexpr int WAIT_AUDIT = 1;
    constexpr int DRIVER_DISABLED = 2;
    constexpr int DRIVER_USER_TYPE = 2;
    constexpr int ETC_COST_TYPE = 30;
    constexpr int WAYBILL_CANCELLED = 50;

    // 任何校验失败、写入异常或提交异常都会触发回滚。
    class Transaction
    {
        EtcPayRepository& repository;
        bool committed = false;
    public:
        explicit Transaction(EtcPayRepository& repository) : repository(repository) { repository.beginTransaction(); }
        ~Transaction() { if (!committed) repository.rollbackTransaction(); }
        void commit() { repository.commitTransaction(); committed = true; }
        Transaction(const Transaction&) = delete;
        Transaction& operator=(const Transaction&) = delete;
    };

    int64_t nextId()
    {
        const auto id = SnowFlake::getInstance()->nextId();
        if (!id || id > static_cast<uint64_t>((std::numeric_limits<int64_t>::max)()))
            throw std::runtime_error("ETC ID generation failed");
        return static_cast<int64_t>(id);
    }
}

EtcPayService::EtcPayService(EtcPayRepository& repository, std::function<int64_t()> idGenerator)
    : repository(repository), idGenerator(idGenerator ? std::move(idGenerator) : nextId)
{
}

EtcDriverInfo EtcPayService::checkDriver(int64_t driverId)
{
    if (driverId <= 0) throw EtcPayBusinessError(u8"登录司机编号无效");
    const auto driver = repository.selectDriver(driverId);
    if (!driver || driver->deletedFlag || driver->status == DRIVER_DISABLED || driver->enterpriseId <= 0)
        throw EtcPayBusinessError(u8"司机不存在、已禁用或未关联企业");
    return *driver;
}

EtcCategoryInfo EtcPayService::checkReferences(const EtcPayDO& expense)
{
    if (!repository.selectVehicle(expense.getVehicleId(), expense.getEnterpriseId()))
        throw EtcPayBusinessError(u8"车辆不存在、已删除或不属于当前企业");
    if (expense.getWaybillIdPtr())
    {
        const auto waybill = repository.selectWaybill(expense.getWaybillId(), expense.getEnterpriseId());
        if (!waybill || waybill->waybillStatus == WAYBILL_CANCELLED)
            throw EtcPayBusinessError(u8"运单不存在、不属于当前企业或已作废");
        if (waybill->driverId != expense.getDriverId() || waybill->vehicleId != expense.getVehicleId())
            throw EtcPayBusinessError(u8"运单与当前司机或车辆不匹配");
        if (repository.selectConfirmed(expense.getWaybillId(), expense.getEnterpriseId()))
            throw EtcPayBusinessError(u8"运单已确认费用，不能新增或编辑ETC费用");
    }
    const auto category = repository.selectCategory(expense.getCategoryId());
    if (!category || category->deletedFlag || category->costType != ETC_COST_TYPE)
        throw EtcPayBusinessError(u8"费用分类不存在、已删除或不是ETC分类");
    if (category->payMode != 1 && category->payMode != 3)
        throw EtcPayBusinessError(u8"ETC费用分类的支付方式不受支持");
    if (category->payMode != expense.getPayMode())
        throw EtcPayBusinessError(u8"支付方式与费用分类不一致");
    return *category;
}

EtcPayDTO::Wrapper EtcPayService::toDTO(const EtcPayDO& expense)
{
    auto result = EtcPayDTO::createShared();
    result->etcPayId = std::to_string(expense.getEtcPayId());
    if (expense.getWaybillIdPtr()) result->waybillId = std::to_string(expense.getWaybillId());
    result->vehicleId = std::to_string(expense.getVehicleId());
    result->categoryId = std::to_string(expense.getCategoryId());
    result->payMode = expense.getPayMode();
    result->amount = expense.getAmount();
    result->attachment = expense.getAttachment();
    if (expense.getRemarkPtr()) result->remark = expense.getRemark();
    return result;
}

EtcPayDTO::Wrapper EtcPayService::addEtcPay(const EtcPayAddDTO::Wrapper& dto, int64_t driverId)
{
    const auto error = dto ? dto->validate() : u8"请求体不能为空";
    if (!error.empty()) throw EtcPayBusinessError(error);
    std::string amount;
    const auto amountError = EtcPayAmount::format(dto->amount, amount);
    if (!amountError.empty()) throw EtcPayBusinessError(amountError);
    Transaction transaction(repository);
    const auto driver = checkDriver(driverId);
    EtcPayDO expense;
    expense.setEnterpriseId(driver.enterpriseId);
    expense.setDriverId(driver.driverId);
    expense.setVehicleId(std::stoll(*dto->vehicleId));
    expense.setCategoryId(std::stoll(*dto->categoryId));
    if (dto->waybillId) expense.setWaybillId(std::stoll(*dto->waybillId));
    expense.setPayMode(dto->payMode.getValue(0));
    const auto category = checkReferences(expense);
    expense.setEtcPayId(idGenerator());
    const auto tabulationId = idGenerator();
    if (expense.getEtcPayId() <= 0 || tabulationId <= 0 || expense.getEtcPayId() == tabulationId)
        throw std::runtime_error("ETC generated invalid IDs");
    // 分类快照和创建人信息来自数据库及登录身份，不接受客户端自行指定。
    expense.setCostType(category.costType);
    expense.setCategoryName(category.categoryName);
    expense.setPayMode(category.payMode);
    expense.setAmount(dto->amount.getValue(0));
    expense.setAttachment(*dto->attachment);
    if (dto->remark) expense.setRemark(*dto->remark);
    expense.setAuditStatus(WAIT_AUDIT);
    expense.setCreateUserId(driver.driverId);
    expense.setCreateUserName(driver.driverName);
    expense.setCreateUserType(DRIVER_USER_TYPE);
    expense.setCreateUserTypeDesc(u8"司机");
    repository.insertEtcPay(expense, amount);
    repository.insertTabulation(tabulationId, expense, amount);
    auto result = toDTO(expense);
    transaction.commit();
    return result;
}

EtcPayDTO::Wrapper EtcPayService::modifyEtcPay(const EtcPayModifyDTO::Wrapper& dto, int64_t driverId)
{
    const auto error = dto ? dto->validate() : u8"请求体不能为空";
    if (!error.empty()) throw EtcPayBusinessError(error);
    std::string amount;
    const auto amountError = EtcPayAmount::format(dto->amount, amount);
    if (!amountError.empty()) throw EtcPayBusinessError(amountError);
    Transaction transaction(repository);
    const auto driver = checkDriver(driverId);
    auto expense = repository.selectEtcPay(std::stoll(*dto->etcPayId), driver.enterpriseId, driver.driverId);
    if (!expense) throw EtcPayBusinessError(u8"ETC费用不存在或不属于当前司机");
    if (expense->getAuditStatus() != WAIT_AUDIT)
        throw EtcPayBusinessError(u8"仅待审核的ETC费用允许编辑");
    if (expense->getCostType() != ETC_COST_TYPE)
        throw EtcPayBusinessError(u8"ETC费用类型异常");
    checkReferences(*expense);
    const auto summary = repository.selectTabulation(*expense);
    if (!summary) throw EtcPayBusinessError(u8"ETC费用缺少汇总记录，请联系管理员核查");
    if (summary->auditStatus != WAIT_AUDIT)
        throw EtcPayBusinessError(u8"费用汇总已审核，不能编辑ETC费用");
    expense->setAmount(dto->amount.getValue(0));
    expense->setAttachment(*dto->attachment);
    // 省略或传 null 时保留旧备注，显式传空字符串时清空。
    if (dto->remark) expense->setRemark(*dto->remark);
    repository.updateEtcPay(*expense, amount);
    repository.updateTabulation(summary->tabulationId, *expense, amount);
    auto result = toDTO(*expense);
    transaction.commit();
    return result;
}
