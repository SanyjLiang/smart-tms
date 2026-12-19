#include "stdafx.h"
#include "WaybillController_bugui.h"

#include "Message.h"
#include "../../service/waybill/WaybillService_bugui.h"
#include "service/systemlog/SystemLogService.h"

#include <exception>
#include <string>

// Cancel a waybill
WaybillVoidJsonVO::Wrapper WaybillController_bugui::executeVoidWaybill(const WaybillVoidDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = WaybillVoidJsonVO::createShared();

	// 1. The request body is required
	if (!dto)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "request body invalidate.";
		return jvo;
	}
	const std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = errmsg;
		return jvo;
	}

	// 2. Run the business rule
	bool succeeded = false;
	std::string failReason;
	try
	{
		jvo->success(WaybillService_bugui().voidWaybill(dto, payload));
		succeeded = true;
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("WaybillController", "cancel waybill failed: %s", e.what());
		jvo->init(nullptr, RS_FAIL);
		jvo->message = e.what();
		failReason = e.what();
	}

	// 3. Report the operate log and the bill log
	SystemLogService().addOperateLog(payload, u8"运单", u8"取消运单",
		"/app/platform/waybill/cancel", "POST", std::string(), succeeded, failReason);
	if (succeeded)
	{
		SystemLogService().addDataTracerLog(payload, 6, dto->waybillId.getValue(0), 2, u8"取消运单");
	}
	return jvo;
}

// Payable settlement
PayableSettleJsonVO::Wrapper WaybillController_bugui::executeSettlePayable(const PayableSettleDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = PayableSettleJsonVO::createShared();

	if (!dto)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "request body invalidate.";
		return jvo;
	}
	const std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = errmsg;
		return jvo;
	}

	bool succeeded = false;
	std::string failReason;
	try
	{
		jvo->success(WaybillService_bugui().settlePayable(dto, payload));
		succeeded = true;
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("WaybillController", "payable settlement failed: %s", e.what());
		jvo->init(nullptr, RS_FAIL);
		jvo->message = e.what();
		failReason = e.what();
	}

	SystemLogService().addOperateLog(payload, u8"付款单", u8"应付结算",
		"/app/platform/waybill/payable-settlement", "POST", std::string(), succeeded, failReason);
	if (succeeded)
	{
		SystemLogService().addDataTracerLog(payload, 8, dto->waybillId.getValue(0), 1, u8"应付结算");
	}
	return jvo;
}

// Oil card recharge
FuelRechargeJsonVO::Wrapper WaybillController_bugui::executeRechargeOilCard(const FuelRechargeDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = FuelRechargeJsonVO::createShared();

	if (!dto)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "request body invalidate.";
		return jvo;
	}
	const std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = errmsg;
		return jvo;
	}

	bool succeeded = false;
	std::string failReason;
	try
	{
		jvo->success(WaybillService_bugui().rechargeOilCard(dto, payload));
		succeeded = true;
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("WaybillController", "oil card recharge failed: %s", e.what());
		jvo->init(nullptr, RS_FAIL);
		jvo->message = e.what();
		failReason = e.what();
	}

	SystemLogService().addOperateLog(payload, u8"油卡", u8"油卡充值申请",
		"/app/platform/waybill/oil-card-recharge", "POST", std::string(), succeeded, failReason);
	if (succeeded)
	{
		SystemLogService().addDataTracerLog(payload, 10, dto->waybillId.getValue(0), 1, u8"油卡充值申请");
	}
	return jvo;
}
