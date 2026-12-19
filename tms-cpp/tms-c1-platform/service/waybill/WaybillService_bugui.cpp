#include "stdafx.h"
#include "WaybillService_bugui.h"
#include "../../dao/waybill/WaybillDAO_bugui.h"
#include "../../dao/pay/PayOrderDAO_bugui.h"
#include "../../dao/serial/SerialNumberDAO_bugui.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

#include <cstdint>
#include <stdexcept>
#include <string>

namespace
{
	// waybill_status: 30 completed, 50 cancelled
	constexpr std::int32_t WAYBILL_STATUS_COMPLETED = 30;
	constexpr std::int32_t WAYBILL_STATUS_CANCELLED = 50;
	// cash_pay_status: 1 means the cash side has been paid
	constexpr std::int32_t CASH_PAY_STATUS_PAID = 1;
	// pay_order_type: 0 cash
	constexpr std::int32_t PAY_ORDER_TYPE_CASH = 0;
	// pay_order_status: 1 paid
	constexpr std::int32_t PAY_ORDER_STATUS_PAID = 1;
	// audit_status of a new recharge application: 1 waiting for approval
	constexpr std::int32_t AUDIT_STATUS_WAITING = 1;

	// Tolerant string -> int64 conversion, an invalid value becomes 0
	std::int64_t operatorIdOf(const PayloadDTO& payload)
	{
		try { return std::stoll(payload.getId()); }
		catch (...) { return 0; }
	}

	// True when the decimal text is greater than zero
	bool isPositiveAmount(const std::string& text)
	{
		try { return std::stod(text) > 0.0; }
		catch (...) { return false; }
	}

	// Decimal text -> double, an invalid value becomes 0
	double toDouble(const std::string& text)
	{
		try { return std::stod(text); }
		catch (...) { return 0.0; }
	}

	// Today as yyyyMMdd, used by the serial number rule
	std::string todayText()
	{
		return SimpleDateTimeFormat::format("%Y%m%d");
	}

	// The waybill must belong to the enterprise of the login identity
	void checkEnterprise(std::int64_t waybillEnterpriseId, const PayloadDTO& payload)
	{
		const std::int64_t currentEnterpriseId = payload.getEnterpriseId();
		if (currentEnterpriseId > 0 && waybillEnterpriseId != currentEnterpriseId)
		{
			throw std::runtime_error(u8"无权操作该运单");
		}
	}
}

// Cancel the waybill: status -> 50
WaybillVoidVO::Wrapper WaybillService_bugui::voidWaybill(const WaybillVoidDTO::Wrapper& dto, const PayloadDTO& payload)
{
	WaybillDAO_bugui dao;
	WaybillVoidSnapshot waybill = dao.selectVoidSnapshotById(dto->waybillId.getValue(0));
	if (waybill.waybillId == 0)
	{
		throw std::runtime_error(u8"运单不存在");
	}
	checkEnterprise(waybill.enterpriseId, payload);

	// An already cancelled waybill can not be cancelled again
	if (waybill.waybillStatus == WAYBILL_STATUS_CANCELLED)
	{
		throw std::runtime_error(u8"运单已作废，请勿重复操作");
	}
	// Once the receivable settlement has been submitted the waybill is frozen
	if (waybill.submitReceiveFlag == 1)
	{
		throw std::runtime_error(u8"运单已提交应收核算，无法作废");
	}
	// Any valid pay order blocks the cancel action
	if (dao.countActivePayOrder(waybill.waybillId) > 0)
	{
		throw std::runtime_error(u8"运单存在有效付款单，无法作废");
	}
	// The status is checked again in the where clause
	if (dao.updateToCancel(waybill.waybillId, std::string(), false) != 1)
	{
		throw std::runtime_error(u8"运单状态已变更，请刷新后重试");
	}

	auto vo = WaybillVoidVO::createShared();
	vo->waybillId = static_cast<v_uint64>(waybill.waybillId);
	vo->waybillNumber = waybill.waybillNumber;
	vo->waybillStatus = WAYBILL_STATUS_CANCELLED;
	return vo;
}

// Create the cash pay order, write the receiving bank and mark the waybill as paid
PayableSettleVO::Wrapper WaybillService_bugui::settlePayable(const PayableSettleDTO::Wrapper& dto, const PayloadDTO& payload)
{
	WaybillDAO_bugui waybillDao;
	WaybillSettleSnapshot waybill = waybillDao.selectSettleSnapshotById(dto->waybillId.getValue(0));
	if (waybill.waybillId == 0)
	{
		throw std::runtime_error(u8"运单不存在");
	}
	checkEnterprise(waybill.enterpriseId, payload);

	// Only the completed waybill can be settled
	if (waybill.waybillStatus != WAYBILL_STATUS_COMPLETED)
	{
		throw std::runtime_error(u8"只有运输完成的运单可以结算");
	}
	// The payable settlement can be submitted only once
	if (waybill.cashPayStatus == CASH_PAY_STATUS_PAID)
	{
		throw std::runtime_error(u8"该运单应付结算已提交");
	}
	// The oil card cost is settled by the recharge flow, only the cash part is settled here
	if (!isPositiveAmount(waybill.payableCashAmount))
	{
		throw std::runtime_error(u8"该运单没有可结算的现金费用");
	}

	// Pay order number: rule TFK[yyyy][mm][dd][nnnn] of t_serial_number
	SerialNumberDAO_bugui serialDao;
	const std::string payOrderNumber = serialDao.nextNumber(u8"付款单号", todayText());
	if (payOrderNumber.empty())
	{
		throw std::runtime_error(u8"付款单号生成失败");
	}

	PayOrderInsert order;
	order.payOrderId = static_cast<std::int64_t>(SnowFlake::getInstance()->nextId());
	order.payOrderNumber = payOrderNumber;
	order.waybillId = waybill.waybillId;
	order.orderId = waybill.orderId;
	order.shipperId = waybill.shipperId;
	order.driverId = waybill.driverId;
	order.vehicleId = waybill.vehicleId;
	order.fleetId = waybill.fleetId;
	order.oilCardId = 0;
	order.enterpriseId = waybill.enterpriseId;
	order.payOrderType = PAY_ORDER_TYPE_CASH;
	order.payOrderStatus = PAY_ORDER_STATUS_PAID;
	order.orderType = 1;
	order.payableTotalAmount = waybill.payableCashAmount;
	order.remark = dto->remark.getValue("");
	order.createUserId = operatorIdOf(payload);
	order.createUserName = payload.getUsername();

	// The receiving bank is filled by the client, no bank id lookup is needed
	BankInfo bank;
	bank.found = true;
	bank.bankName = dto->bankName.getValue("");
	bank.accountName = dto->accountName.getValue("");
	bank.accountNo = dto->bankAccount.getValue("");

	// The pay order, its receiver and the waybill status must be written atomically
	PayOrderDAO_bugui payOrderDao;
	SqlSession* session = waybillDao.getSqlSession();
	payOrderDao.setSqlSession(session);
	payOrderDao.setAutoRelease(false);

	session->beginTransaction();
	try
	{
		if (payOrderDao.insertPayOrder(order) != 1)
		{
			throw std::runtime_error(u8"付款单保存失败");
		}
		const std::int64_t receiveId = static_cast<std::int64_t>(SnowFlake::getInstance()->nextId());
		if (payOrderDao.insertPayOrderReceive(receiveId, order.payOrderId, bank) != 1)
		{
			throw std::runtime_error(u8"付款单收款信息保存失败");
		}
		if (waybillDao.updateCashPayStatusPaid(waybill.waybillId) != 1)
		{
			throw std::runtime_error(u8"该运单应付结算已提交");
		}
		session->commitTransaction();
	}
	catch (...)
	{
		session->rollbackTransaction();
		throw;
	}

	auto vo = PayableSettleVO::createShared();
	vo->waybillId = static_cast<v_uint64>(waybill.waybillId);
	vo->waybillNumber = waybill.waybillNumber;
	vo->payableAmount = toDouble(waybill.payableCashAmount);
	vo->bankName = bank.bankName;
	vo->accountName = bank.accountName;
	vo->bankAccount = bank.accountNo;
	vo->payStatus = CASH_PAY_STATUS_PAID;
	vo->payStatusName = ZH_WORDS_GETTER("waybill.pay-status.paid");
	return vo;
}

// Create the oil card recharge application of the waybill
FuelRechargeVO::Wrapper WaybillService_bugui::rechargeOilCard(const FuelRechargeDTO::Wrapper& dto, const PayloadDTO& payload)
{
	WaybillDAO_bugui dao;
	WaybillSettleSnapshot waybill = dao.selectSettleSnapshotById(dto->waybillId.getValue(0));
	if (waybill.waybillId == 0)
	{
		throw std::runtime_error(u8"运单不存在");
	}
	checkEnterprise(waybill.enterpriseId, payload);

	// Only the completed waybill can recharge the oil card
	if (waybill.waybillStatus != WAYBILL_STATUS_COMPLETED)
	{
		throw std::runtime_error(u8"只有运输完成的运单可以申请油卡充值");
	}
	// The oil card cost is split from the payable settlement, so the settlement must not be done
	if (waybill.cashPayStatus == CASH_PAY_STATUS_PAID)
	{
		throw std::runtime_error(u8"该运单应付结算已提交，无法充值");
	}
	// The recharge amount comes from the oil card cost of the waybill
	if (!isPositiveAmount(waybill.payableOilCardAmount))
	{
		throw std::runtime_error(u8"该运单没有可充值的油卡费用");
	}
	// The same waybill can be recharged only once
	if (dao.countRechargeApply(waybill.waybillId) > 0)
	{
		throw std::runtime_error(u8"该运单已提交过油卡充值申请");
	}

	// The oil card must exist, be usable and belong to the enterprise of the waybill
	const std::int64_t oilCardId = static_cast<std::int64_t>(dto->oilCardId.getValue(0));
	OilCardSnapshot card = dao.selectOilCard(oilCardId);
	if (card.oilCardId == 0 || card.deletedFlag != 0 || card.disabledFlag != 0)
	{
		throw std::runtime_error(u8"油卡不存在或已停用");
	}
	if (card.enterpriseId > 0 && waybill.enterpriseId > 0 && card.enterpriseId != waybill.enterpriseId)
	{
		throw std::runtime_error(u8"油卡不属于该运单所属企业");
	}

	// Recharge application number: rule TYKCZ[yyyy][mm][dd][nnnn] of t_serial_number
	SerialNumberDAO_bugui serialDao;
	const std::string applyNo = serialDao.nextNumber(u8"油卡充值申请", todayText());
	if (applyNo.empty())
	{
		throw std::runtime_error(u8"充值单号生成失败");
	}

	RechargeApplyInsert row;
	row.rechargeApplyId = static_cast<std::int64_t>(SnowFlake::getInstance()->nextId());
	row.rechargeApplyNo = applyNo;
	row.orderType = waybill.orderType > 0 ? waybill.orderType : 1;
	row.enterpriseId = waybill.enterpriseId;
	row.masterOilCardEnterpriseId = card.masterEnterpriseId > 0 ? card.masterEnterpriseId : card.enterpriseId;
	row.oilCardId = card.oilCardId;
	row.oilCardNo = card.oilCardNo;
	row.waybillId = waybill.waybillId;
	row.driverId = waybill.driverId;
	row.vehicleId = waybill.vehicleId;
	row.amount = waybill.payableOilCardAmount;
	row.remark = dto->remark.getValue("");
	row.createUserId = operatorIdOf(payload);
	row.createUserName = payload.getUsername();
	row.masterOilCardId = card.masterOilCardId;
	row.masterOilCardNo = card.masterOilCardNo;

	if (dao.insertRechargeApply(row) != 1)
	{
		throw std::runtime_error(u8"充值申请保存失败");
	}

	auto vo = FuelRechargeVO::createShared();
	vo->rechargeApplyId = static_cast<v_uint64>(row.rechargeApplyId);
	vo->rechargeApplyNo = row.rechargeApplyNo;
	vo->waybillId = static_cast<v_uint64>(waybill.waybillId);
	vo->waybillNumber = waybill.waybillNumber;
	vo->oilCardNo = card.oilCardNo;
	vo->amount = toDouble(waybill.payableOilCardAmount);
	vo->auditStatus = AUDIT_STATUS_WAITING;
	vo->auditStatusName = ZH_WORDS_GETTER("waybill.audit-status.waiting");
	return vo;
}
