/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 15:42:28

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
#include "WaybillStatusService.h"
#include "dao/waybill/WaybillStatusDAO.h"
#include "dao/pay_order/PayOrderDAO.h"
#include "dao/pay_order/PayOrderReceiveDAO.h"
#include "dao/serial_number/SerialNumberDAO.h"
#include "dao/oil_card/OilCardDAO.h"
#include "dao/oil_card_recharge/OilCardRechargeApplyDAO.h"
#include "domain/do/oil_card_recharge/OilCardRechargeApplyDO.h"
#include "id/SnowFlake.h"
#include <cstdint>
#include <stdexcept>
#include <string>

CompleteWaybillVO::Wrapper WaybillStatusService::completeWaybill(uint64_t waybillId,
	const std::string& completeTime)
{
	WaybillStatusDAO dao;

	// The waybill must exist
	PtrWaybillDO waybill = dao.selectById(waybillId);
	if (!waybill)
		throw std::runtime_error("waybill does not exist.");

	// Only the waybill in transport can be completed
	if (waybill->getWaybillStatus() != STATUS_TRANSPORTING)
		throw std::runtime_error("only the waybill in transport can be completed.");

	// Update only the columns of this operation, the other columns keep their values
	WaybillDO update;
	update.setWaybillId(waybillId);
	update.setWaybillStatus(STATUS_COMPLETED);
	update.setCompleteTime(completeTime);

	// The status is checked again in the where clause, so two requests can not both succeed
	std::string where = "waybill_id = " + std::to_string(waybillId) +
		" AND waybill_status = " + std::to_string(STATUS_TRANSPORTING);
	if (dao.update(update, where) != 1)
		throw std::runtime_error("waybill status has been changed, please refresh.");

	// DO -> VO
	auto vo = CompleteWaybillVO::createShared();
	vo->waybillId = waybillId;
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->waybillStatus = STATUS_COMPLETED;
	vo->completeTime = completeTime;
	return vo;
}

CancelWaybillVO::Wrapper WaybillStatusService::cancelWaybill(uint64_t waybillId)
{
	WaybillStatusDAO dao;

	// The waybill must exist
	PtrWaybillDO waybill = dao.selectById(waybillId);
	if (!waybill)
		throw std::runtime_error("waybill does not exist.");

	// An already cancelled waybill can not be cancelled again
	if (waybill->getWaybillStatus() == STATUS_CANCELLED)
		throw std::runtime_error("the waybill has already been cancelled.");

	// Only the status is changed, the other columns keep their values
	WaybillDO update;
	update.setWaybillId(waybillId);
	update.setWaybillStatus(STATUS_CANCELLED);

	// The status is checked again in the where clause, so two requests can not both succeed
	std::string where = "waybill_id = " + std::to_string(waybillId) +
		" AND waybill_status <> " + std::to_string(STATUS_CANCELLED);
	if (dao.update(update, where) != 1)
		throw std::runtime_error("waybill status has been changed, please refresh.");

	// DO -> VO
	auto vo = CancelWaybillVO::createShared();
	vo->waybillId = waybillId;
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->waybillStatus = STATUS_CANCELLED;
	return vo;
}

PayableSettlementVO::Wrapper WaybillStatusService::payableSettlement(uint64_t waybillId,
	const std::string& bankName, const std::string& accountName, const std::string& bankAccount,
	const std::string& remark, const std::string& operatorId, const std::string& operatorName)
{
	WaybillStatusDAO waybillDAO;
	PtrWaybillDO waybill = waybillDAO.selectById(waybillId);
	if (!waybill)
		throw std::runtime_error("waybill does not exist.");

	// Only the completed waybill can be settled
	if (waybill->getWaybillStatus() != STATUS_COMPLETED)
		throw std::runtime_error("only the completed waybill can be settled.");

	// The payable settlement can be submitted only once
	if (waybill->getCashPayStatus() == PAY_STATUS_PAID)
		throw std::runtime_error("the payable settlement has already been submitted.");

	// The oil card cost is settled by the oil card recharge flow, only the cash part is settled here
	double amount = waybill->getPayableCashAmount();
	if (amount <= 0)
		throw std::runtime_error("the waybill has no payable cash amount to settle.");

	// Generate the pay order number, rule TFK[yyyy][mm][dd][nnnn]
	std::string payOrderNumber = SerialNumberDAO().nextNumber(7);
	if (payOrderNumber.empty())
		throw std::runtime_error("pay order number can not be generated.");

	const uint64_t payOrderId = SnowFlake::getInstance()->nextId();
	const uint64_t operatorUserId = operatorId.empty() ? 0 : std::stoull(operatorId);

	PayOrderDO payOrder;
	payOrder.setPayOrderId(payOrderId);
	payOrder.setPayOrderNumber(payOrderNumber);
	payOrder.setWaybillId(waybillId);
	payOrder.setOrderType(1);
	payOrder.setEnterpriseId(waybill->getEnterpriseId());
	payOrder.setShipperId(waybill->getShipperId());
	payOrder.setDriverId(waybill->getDriverId());
	payOrder.setVehicleId(waybill->getVehicleId());
	payOrder.setPayOrderType(1);
	payOrder.setPayableTotalAmount(amount);
	payOrder.setPayOrderStatus(1);
	payOrder.setVerificationFlag(0);
	payOrder.setRemark(remark);
	payOrder.setCreateUserId(operatorUserId);
	payOrder.setCreateUserName(operatorName);

	PayOrderReceiveDO receive;
	receive.setPayOrderReceiveId(SnowFlake::getInstance()->nextId());
	receive.setPayOrderId(payOrderId);
	receive.setReceiveBankName(bankName);
	receive.setReceiveAccountName(accountName);
	receive.setReceiveBankAccount(bankAccount);

	// The three writes must succeed or fail together
	PayOrderDAO payOrderDAO;
	payOrderDAO.setSqlSession(waybillDAO.getSqlSession());
	payOrderDAO.setAutoRelease(false);
	PayOrderReceiveDAO receiveDAO;
	receiveDAO.setSqlSession(waybillDAO.getSqlSession());
	receiveDAO.setAutoRelease(false);

	waybillDAO.getSqlSession()->beginTransaction();
	try
	{
		if (payOrderDAO.insert(payOrder) != 1)
			throw std::runtime_error("pay order can not be created.");
		if (receiveDAO.insert(receive) != 1)
			throw std::runtime_error("pay order receive information can not be created.");

		// The status is checked again in the where clause, so two requests can not both succeed
		WaybillDO update;
		update.setWaybillId(waybillId);
		update.setCashPayStatus(PAY_STATUS_PAID);
		std::string where = "waybill_id = " + std::to_string(waybillId) +
			" AND cash_pay_status <> " + std::to_string(PAY_STATUS_PAID);
		if (waybillDAO.update(update, where) != 1)
			throw std::runtime_error("the payable settlement has already been submitted.");

		waybillDAO.getSqlSession()->commitTransaction();
	}
	catch (...)
	{
		waybillDAO.getSqlSession()->rollbackTransaction();
		throw;
	}

	// DO -> VO
	auto vo = PayableSettlementVO::createShared();
	vo->waybillId = waybillId;
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->payableAmount = amount;
	vo->bankName = bankName;
	vo->accountName = accountName;
	vo->bankAccount = bankAccount;
	vo->payStatus = PAY_STATUS_PAID;
	vo->payStatusName = ZH_WORDS_GETTER("waybill.example.payStatusName");
	return vo;
}

OilCardRechargeVO::Wrapper WaybillStatusService::oilCardRecharge(uint64_t waybillId,
	uint64_t oilCardId, const std::string& remark,
	const std::string& operatorId, const std::string& operatorName)
{
	WaybillStatusDAO waybillDAO;
	PtrWaybillDO waybill = waybillDAO.selectById(waybillId);
	if (!waybill)
		throw std::runtime_error("waybill does not exist.");

	// Only the completed waybill can recharge the oil card
	if (waybill->getWaybillStatus() != STATUS_COMPLETED)
		throw std::runtime_error("only the completed waybill can recharge the oil card.");

	// The oil card cost is split from the payable settlement, so it can be recharged only before the settlement
	if (waybill->getCashPayStatus() == PAY_STATUS_PAID)
		throw std::runtime_error("the payable settlement has already been submitted.");

	double amount = waybill->getPayableOilCardAmount();
	if (amount <= 0)
		throw std::runtime_error("the waybill has no oil card cost to be recharged.");

	// The same waybill can be recharged only once
	OilCardRechargeApplyDAO applyDAO;
	if (applyDAO.countByWaybillId(waybillId) > 0)
		throw std::runtime_error("the oil card of this waybill has already been recharged.");

	// The oil card must exist and must be available
	OilCardDAO oilCardDAO;
	PtrOilCardDO oilCard = oilCardDAO.selectById(oilCardId);
	if (!oilCard)
		throw std::runtime_error("oil card does not exist.");
	if (oilCard->getDisabledFlag() == 1)
		throw std::runtime_error("the oil card is disabled.");
	// The card must belong to the enterprise of the waybill when the card has an owner
	if (oilCard->getEnterpriseId() > 0 && waybill->getEnterpriseId() > 0
		&& oilCard->getEnterpriseId() != waybill->getEnterpriseId())
		throw std::runtime_error("the oil card does not belong to this enterprise.");

	// Generate the recharge application number, rule TYKCZ[yyyy][mm][dd][nnnn]
	std::string applyNo = SerialNumberDAO().nextNumber(29);
	if (applyNo.empty())
		throw std::runtime_error("recharge application number can not be generated.");

	const uint64_t applyId = SnowFlake::getInstance()->nextId();
	const uint64_t operatorUserId = operatorId.empty() ? 0 : std::stoull(operatorId);

	OilCardRechargeApplyDO apply;
	apply.setRechargeApplyId(applyId);
	apply.setRechargeApplyNo(applyNo);
	apply.setOrderType(1);
	apply.setEnterpriseId(waybill->getEnterpriseId());
	apply.setNftEnterpriseId(0);
	apply.setMasterOilCardEnterpriseId(oilCard->getEnterpriseId());
	apply.setMasterOilCardId(oilCard->getMasterOilCardId());
	apply.setOilCardId(oilCardId);
	apply.setOilCardNo(oilCard->getOilCardNo());
	apply.setWaybillId(waybillId);
	apply.setDriverId(waybill->getDriverId());
	apply.setVehicleId(waybill->getVehicleId());
	apply.setAmount(amount);
	apply.setNftAmount(0);
	apply.setVerificationFlag(0);
	apply.setRechargeFlag(0);
	apply.setAuditStatus(1);
	apply.setAddPreDistributionBalanceFlag(0);
	apply.setReducePreDistributionBalanceFlag(0);
	apply.setDisabledFlag(0);
	apply.setOilCardNftFlag(0);
	apply.setRemark(remark);
	apply.setCreateUserId(operatorUserId);
	apply.setCreateUserName(operatorName);

	// The oil card keeps the planned recharge amount up to date
	OilCardDO oilCardUpdate;
	oilCardUpdate.setOilCardId(oilCardId);
	oilCardUpdate.setPreRechargeAmount(oilCard->getPreRechargeAmount() + amount);

	applyDAO.setSqlSession(oilCardDAO.getSqlSession());
	applyDAO.setAutoRelease(false);

	oilCardDAO.getSqlSession()->beginTransaction();
	try
	{
		if (applyDAO.insert(apply) != 1)
			throw std::runtime_error("recharge application can not be created.");
		if (oilCardDAO.update(oilCardUpdate) != 1)
			throw std::runtime_error("oil card can not be updated.");
		oilCardDAO.getSqlSession()->commitTransaction();
	}
	catch (...)
	{
		oilCardDAO.getSqlSession()->rollbackTransaction();
		throw;
	}

	// DO -> VO
	auto vo = OilCardRechargeVO::createShared();
	vo->rechargeApplyId = applyId;
	vo->rechargeApplyNo = applyNo;
	vo->waybillId = waybillId;
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->oilCardNo = oilCard->getOilCardNo();
	vo->amount = amount;
	vo->auditStatus = 1;
	vo->auditStatusName = ZH_WORDS_GETTER("waybill.example.auditStatusName");
	return vo;
}
