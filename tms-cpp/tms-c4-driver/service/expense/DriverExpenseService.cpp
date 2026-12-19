/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/28 15:35:00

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
#include "DriverExpenseService.h"
#include "dao/expense/CarCostCashReceiveDAO.h"
#include "dao/expense/CarCostUreaPayDAO.h"
#include "dao/expense/CarCostTabulationDAO.h"
#include "id/SnowFlake.h"
#include "SimpleDateTimeFormat.h"

uint64_t DriverExpenseService::applyAdvance(const ApplyAdvanceDTO::Wrapper& dto, uint64_t driverId, const std::string& driverName)
{
	SnowFlake* sf = SnowFlake::getInstance();
	uint64_t cashReceiveId = sf->nextId();
	uint64_t tabulationId = sf->nextId();
	std::string nowTime = SimpleDateTimeFormat::format();

	// 1. 插入 t_car_cost_cash_receive
	CarCostCashReceiveDO receiveDO;
	receiveDO.setCashReceiveId(cashReceiveId);
	receiveDO.setEnterpriseId(1ULL);
	receiveDO.setWaybillId(dto->waybillId ? dto->waybillId.getValue(0) : 0ULL);
	receiveDO.setDriverId(driverId);
	receiveDO.setVehicleId(dto->vehicleId.getValue(0));
	receiveDO.setAmount(dto->amount.getValue(0.0));
	receiveDO.setAttachment(dto->attachment ? dto->attachment.getValue("") : "");
	receiveDO.setRemark(dto->remark ? dto->remark.getValue("") : "");
	receiveDO.setAuditStatus(1); // 1: 待审核
	receiveDO.setAuditRemark("");
	receiveDO.setCreateUserId(driverId);
	receiveDO.setCreateUserName(driverName.empty() ? "driver" : driverName);
	receiveDO.setCreateUserType(2); // 2: 司机
	receiveDO.setCreateUserTypeDesc("司机");
	receiveDO.setCreateTime(nowTime);
	receiveDO.setUpdateTime(nowTime);

	CarCostCashReceiveDAO receiveDAO;
	int rows = receiveDAO.insert(receiveDO);
	if (rows <= 0)
	{
		return 0ULL;
	}

	// 2. 插入汇总表 t_car_cost_tabulation
	CarCostTabulationDO tabDO;
	tabDO.setTabulationId(tabulationId);
	tabDO.setEnterpriseId(1ULL);
	tabDO.setWaybillId(dto->waybillId ? dto->waybillId.getValue(0) : 0ULL);
	tabDO.setModuleId(cashReceiveId);
	tabDO.setModuleType(1); // 1: 现金申请 / 出车款
	tabDO.setAmount(dto->amount.getValue(0.0));
	tabDO.setAuditStatus(1); // 1: 待审核
	tabDO.setAuditRemark("");
	tabDO.setDriverId(driverId);
	tabDO.setVehicleId(dto->vehicleId.getValue(0));
	tabDO.setCategoryId(0ULL);
	tabDO.setOilCardId(0ULL);
	tabDO.setCreateUserType(2); // 2: 司机
	tabDO.setCreateUserTypeDesc("司机");
	tabDO.setCreateTime(nowTime);
	tabDO.setUpdateTime(nowTime);

	CarCostTabulationDAO tabDAO;
	tabDAO.insert(tabDO);

	return cashReceiveId;
}

std::pair<bool, std::string> DriverExpenseService::modifyAdvance(const ModifyAdvanceDTO::Wrapper& dto, uint64_t driverId)
{
	CarCostCashReceiveDAO receiveDAO;
	auto record = receiveDAO.selectById(dto->id.getValue(0));

	// 准入检查 1: 记录是否存在
	if (!record)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.not-found") };
	}

	// 准入检查 2: 越权检查 (仅限填报司机本人修改)
	if (driverId > 0 && record->getDriverId() != driverId)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.permission-denied") };
	}

	// 准入检查 3: 状态机红线守卫 (仅待审核=1与已驳回=4允许修改；已打款=3/待打款=2禁止修改)
	int currentStatus = record->getAuditStatus();
	if (currentStatus != 1 && currentStatus != 4)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.status-locked") };
	}

	std::string nowTime = SimpleDateTimeFormat::format();

	// 更新主表记录
	record->setVehicleId(dto->vehicleId.getValue(0));
	record->setWaybillId(dto->waybillId ? dto->waybillId.getValue(0) : 0ULL);
	record->setAmount(dto->amount.getValue(0.0));
	record->setAttachment(dto->attachment ? dto->attachment.getValue("") : "");
	record->setRemark(dto->remark ? dto->remark.getValue("") : "");
	record->setAuditStatus(1); // 重新提交后重置为待审核
	record->setAuditRemark(""); // 清空原驳回备注
	record->setUpdateTime(nowTime);

	int rows = receiveDAO.update(*record);
	if (rows <= 0)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.modify-failed") };
	}

	// 同步更新汇总表
	CarCostTabulationDAO tabDAO;
	tabDAO.updateSync(1, record->getCashReceiveId(), record->getAmount(), record->getVehicleId(), record->getWaybillId(), 0ULL, 1, nowTime);

	return { true, "" };
}

std::pair<bool, std::string> DriverExpenseService::modifyUreaExpense(const ModifyUreaExpenseDTO::Wrapper& dto, uint64_t driverId)
{
	CarCostUreaPayDAO ureaDAO;
	auto record = ureaDAO.selectById(dto->id.getValue(0));

	// 准入检查 1: 记录是否存在
	if (!record)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.not-found") };
	}

	// 准入检查 2: 越权检查 (仅限填报司机本人修改)
	if (driverId > 0 && record->getDriverId() != driverId)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.permission-denied") };
	}

	// 准入检查 3: 状态机红线守卫 (仅待审核=1与已驳回=4允许修改)
	int currentStatus = record->getAuditStatus();
	if (currentStatus != 1 && currentStatus != 4)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.status-locked") };
	}

	std::string nowTime = SimpleDateTimeFormat::format();

	// 更新主表记录
	record->setVehicleId(dto->vehicleId.getValue(0));
	record->setWaybillId(dto->waybillId ? dto->waybillId.getValue(0) : 0ULL);
	record->setPayMode(dto->payMode.getValue(1));
	record->setOilCardId(dto->payMode.getValue(1) == 2 && dto->oilCardId ? dto->oilCardId.getValue(0) : 0ULL);
	record->setAmount(dto->amount.getValue(0.0));
	record->setAttachment(dto->attachment ? dto->attachment.getValue("") : "");
	record->setRemark(dto->remark ? dto->remark.getValue("") : "");
	record->setAuditStatus(1); // 重新提交后重置为待审核
	record->setAuditRemark(""); // 清空原驳回备注
	record->setUpdateTime(nowTime);

	int rows = ureaDAO.update(*record);
	if (rows <= 0)
	{
		return { false, ZH_WORDS_GETTER("driver-expense.msg.modify-urea-failed") };
	}

	// 同步更新汇总表
	CarCostTabulationDAO tabDAO;
	tabDAO.updateSync(6, record->getUreaPayId(), record->getAmount(), record->getVehicleId(), record->getWaybillId(), record->getOilCardId(), 1, nowTime);

	return { true, "" };
}
