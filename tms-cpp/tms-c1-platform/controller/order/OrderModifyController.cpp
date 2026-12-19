#include "stdafx.h"
#include "OrderModifyController.h"
#include "service/order/OrderService.h"
#include "service/systemlog/SystemLogService.h"

OrderIdentityJsonVO::Wrapper OrderModifyController::executeModify(const OrderModifyDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto result = OrderIdentityJsonVO::createShared();
	if (!dto)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	// Validate the request, the rules live in the data object
	const std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = errmsg;
		return result;
	}
	// Without a login identity there is no enterprise scope, reject instead of modifying another enterprise
	if (payload.getId().empty())
	{
		result->init(nullptr, RS_UNAUTHORIZED);
		return result;
	}

	std::string orderNo;
	const bool succeeded = OrderService().modifyOrder(dto, payload, orderNo);

	// Report the operate log and the bill log, a failure of the log never breaks the business
	SystemLogService().addOperateLog(payload, ZH_WORDS_GETTER("order.tag"),
		ZH_WORDS_GETTER("order.modify-order.summary"),
		"/app/platform/order/modify-order", "POST", std::string(), succeeded,
		succeeded ? std::string() : "modify order failed");
	if (succeeded)
	{
		SystemLogService().addDataTracerLog(payload, ZH_WORDS_GETTER("order.tag"),
			dto->orderId.getValue(0), ZH_WORDS_GETTER("order.document-log.update-name"),
			ZH_WORDS_GETTER("order.modify-order.summary"));
	}

	if (!succeeded)
	{
		result->init(nullptr, RS_FAIL);
		return result;
	}

	auto data = OrderIdentityDTO::createShared();
	data->orderId = dto->orderId.getValue(0);
	data->orderNo = orderNo;
	result->success(data);
	return result;
}
