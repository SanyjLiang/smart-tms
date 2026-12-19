#include "stdafx.h"
#include "CompleteWaybillController.h"
#include "WaybillOperateLog.h"
#include "service/waybill/WaybillService.h"

CompleteWaybillJsonVO::Wrapper CompleteWaybillController::execCompleteWaybill(
	const CompleteWaybillDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = CompleteWaybillJsonVO::createShared();
	try
	{
		const auto enterpriseId = payload.getEnterpriseId();
		if (enterpriseId <= 0)
			throw std::invalid_argument(ZH_WORDS_GETTER("waybill.error.systemError"));

		std::string message;
		auto vo = WaybillService().completeWaybill(dto, enterpriseId, message);
		if (!vo)
			throw std::invalid_argument(message.empty()
				? ZH_WORDS_GETTER("waybill.error.finishFailed")
				: message);

		jvo->success(vo);

		// 写操作日志（失败不影响主流程）
		if (dto && dto->waybillId)
		{
			waybill_log::logWaybillOperate(
				static_cast<int64_t>(dto->waybillId.getValue(0)), payload,
				waybill_log::OPERATE_TYPE_UPDATE,
				ZH_WORDS_GETTER("syslog.content.finish-waybill"), "");
		}
	}
	catch (const std::invalid_argument& e)
	{
		OATPP_LOGE("CompleteWaybillController", "complete invalid: %s", e.what());
		jvo->code = RS_PARAMS_INVALID.getCode();   // 9995
		jvo->message = e.what();                   // 中文业务提示
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("CompleteWaybillController", "complete error: %s", e.what());
		jvo->code = RS_FAIL.getCode();
		jvo->message = ZH_WORDS_GETTER("waybill.error.systemError");
	}
	return jvo;
}
