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
#include "UreaPayService.h"
#include "id/SnowFlake.h"
#include <limits>

namespace
{
    constexpr int WAIT_AUDIT = 1;
    constexpr int DRIVER_DISABLED = 2;
    constexpr int DRIVER_USER_TYPE = 2;
    constexpr int UREA_COST_TYPE = 40;
    constexpr int WAYBILL_CANCELLED = 50;

    // 任何校验失败、写入异常或提交异常都会触发回滚。
    class Transaction
    {
        UreaPayRepository& repository;
        bool committed = false;
    public:
        explicit Transaction(UreaPayRepository& repository) : repository(repository) { repository.beginTransaction(); }
        ~Transaction() { if (!committed) repository.rollbackTransaction(); }
        void commit() { repository.commitTransaction(); committed = true; }
        Transaction(const Transaction&) = delete;
        Transaction& operator=(const Transaction&) = delete;
    };

    int64_t nextId()
    {
        const auto id = SnowFlake::getInstance()->nextId();
        if (!id || id > static_cast<uint64_t>((std::numeric_limits<int64_t>::max)()))
            throw std::runtime_error("尿素 ID generation failed");
        return static_cast<int64_t>(id);
    }
}

UreaPayService::UreaPayService(UreaPayRepository& repository, std::function<int64_t()> idGenerator)
    : repository(repository), idGenerator(idGenerator ? std::move(idGenerator) : nextId)
{
}

UreaDriverInfo UreaPayService::checkDriver(int64_t driverId)
{
    if (driverId <= 0) throw UreaPayBusinessError(u8"登录司机编号无效");
    const auto driver = repository.selectDriver(driverId);
    if (!driver || driver->deletedFlag || driver->status == DRIVER_DISABLED || driver->enterpriseId <= 0)
        throw UreaPayBusinessError(u8"司机不存在、已禁用或未关联企业");
    return *driver;
}

UreaCategoryInfo UreaPayService::checkReferences(const CarCostUreaPayDO& expense)
{
    if (!repository.selectVehicle(expense.getVehicleId(), expense.getEnterpriseId()))
        throw UreaPayBusinessError(u8"车辆不存在、已删除或不属于当前企业");
    if (expense.getWaybillIdPtr())
    {
        const auto waybill = repository.selectWaybill(expense.getWaybillId(), expense.getEnterpriseId());
        if (!waybill || waybill->waybillStatus == WAYBILL_CANCELLED)
            throw UreaPayBusinessError(u8"运单不存在、不属于当前企业或已作废");
        if (waybill->driverId != expense.getDriverId() || waybill->vehicleId != expense.getVehicleId())
            throw UreaPayBusinessError(u8"运单与当前司机或车辆不匹配");
        if (repository.selectConfirmed(expense.getWaybillId(), expense.getEnterpriseId()))
            throw UreaPayBusinessError(u8"运单已确认费用，不能新增尿素费用");
    }
    const auto category = repository.selectCategory(expense.getCategoryId());
    if (!category || category->deletedFlag || category->costType != UREA_COST_TYPE)
        throw UreaPayBusinessError(u8"费用分类不存在、已删除或不是尿素分类");
    if (category->payMode != 1 && category->payMode != 2)
        throw UreaPayBusinessError(u8"尿素费用分类的支付方式不受支持");
    if (category->payMode != expense.getPayMode())
        throw UreaPayBusinessError(u8"支付方式与费用分类不一致");
    return *category;
}

UreaPayAddDTO::Wrapper UreaPayService::toDTO(const CarCostUreaPayDO& expense)
{
    auto result = UreaPayAddDTO::createShared();

    if (expense.getWaybillIdPtr()) result->waybillId = std::to_string(expense.getWaybillId());
    result->vehicleId = std::to_string(expense.getVehicleId());
    if (expense.getOilCardIdPtr()) result->oilCardId = std::to_string(expense.getOilCardId());
    result->categoryId = std::to_string(expense.getCategoryId());
    result->payMode = expense.getPayMode();
    result->amount = expense.getAmount();
    result->attachment = expense.getAttachment();
    if (expense.getRemarkPtr()) result->remark = expense.getRemark();
    return result;
}

UreaPayAddDTO::Wrapper UreaPayService::addUreaPay(const UreaPayAddDTO::Wrapper& dto, int64_t driverId)
{
    const auto error = dto ? dto->validate() : u8"请求体不能为空";
    if (!error.empty()) throw UreaPayBusinessError(error);
    std::string amount;
    const auto amountError = UreaPayAmount::format(dto->amount, amount);
    if (!amountError.empty()) throw UreaPayBusinessError(amountError);
    Transaction transaction(repository);
    const auto driver = checkDriver(driverId);
    CarCostUreaPayDO expense;
    expense.setEnterpriseId(driver.enterpriseId);
    expense.setDriverId(driver.driverId);
    expense.setVehicleId(std::stoll(*dto->vehicleId));
    expense.setCategoryId(std::stoll(*dto->categoryId));
    if (dto->waybillId) expense.setWaybillId(std::stoll(*dto->waybillId));
    expense.setPayMode(dto->payMode.getValue(0));
    const auto category = checkReferences(expense);
    if (category.payMode == 2)
    {
        const auto oilCardId = std::stoll(*dto->oilCardId);
        const auto card = repository.selectOilCard(oilCardId, driver.enterpriseId, amount);
        if (!card || card->deletedFlag || card->disabledFlag || card->type != 2)
            throw UreaPayBusinessError(u8"油卡不存在、不属于当前企业、不可用或不是副卡");
        if (card->useVehicleId != expense.getVehicleId())
            throw UreaPayBusinessError(u8"油卡与当前车辆不匹配");
        const auto master = repository.selectOilCard(card->masterOilCardId, driver.enterpriseId, "0.00");
        if (!master || master->deletedFlag || master->disabledFlag || master->type != 1)
            throw UreaPayBusinessError(u8"油卡所属主卡不存在、不属于当前企业或不可用");
        if (!card->sufficientBalance) throw UreaPayBusinessError(u8"油卡余额不足");
        if (expense.getWaybillIdPtr() && repository.selectConflictingOilCard(expense.getWaybillId(),
            driver.enterpriseId, card->fuelType, oilCardId))
            throw UreaPayBusinessError(u8"同一运单不可使用多张同燃料类型油卡");
        expense.setOilCardId(oilCardId);
    }
    // 现金支付不关联油卡；新增只登记费用，不扣减或冻结余额。
    expense.setUreaPayId(idGenerator());
    const auto tabulationId = idGenerator();
    if (expense.getUreaPayId() <= 0 || tabulationId <= 0 || expense.getUreaPayId() == tabulationId)
        throw std::runtime_error("尿素 generated invalid IDs");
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
    repository.insertUreaPay(expense, amount);
    repository.insertTabulation(tabulationId, expense, amount);
    auto result = toDTO(expense);
    transaction.commit();
    return result;
}

