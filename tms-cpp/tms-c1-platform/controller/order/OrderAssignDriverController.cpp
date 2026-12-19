#include "stdafx.h"
#include "OrderAssignDriverController.h"
#include "service/order/OrderService.h"
#include "service/systemlog/SystemLogService.h"

OrderAssignDriverJsonVO::Wrapper OrderAssignDriverController::executeAssignDriver(const OrderAssignDriverDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto result = OrderAssignDriverJsonVO::createShared();
	if (!dto)
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}
	// 参数校验，校验规则写在数据对象里
	const std::string errmsg = dto->validate();
	if (!errmsg.empty())
	{
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = errmsg;
		return result;
	}
	// 没有登录身份就没有企业范围，直接拒绝而不是分配其它企业的订单
	if (payload.getId().empty())
	{
		result->init(nullptr, RS_UNAUTHORIZED);
		return result;
	}

	OrderAssignDriverVO::Wrapper data;
	const bool succeeded = OrderService().assignDriver(dto, payload, data);

	// Report the operate log and the bill log, a failure of the log never breaks the business
	SystemLogService().addOperateLog(payload, ZH_WORDS_GETTER("waybill.tag"),
		ZH_WORDS_GETTER("order.assign-driver.summary"),
		"/app/platform/order/assign-driver", "POST", std::string(), succeeded,
		succeeded ? std::string() : "assign driver failed");
	if (succeeded && data)
	{
		SystemLogService().addDataTracerLog(payload, ZH_WORDS_GETTER("waybill.tag"),
			data->waybillId.getValue(0), ZH_WORDS_GETTER("order.document-log.save-name"),
			ZH_WORDS_GETTER("order.assign-driver.summary"));
	}

	if (!succeeded)
	{
		result->init(nullptr, RS_FAIL);
		return result;
	}
	result->success(data);
	return result;
}

