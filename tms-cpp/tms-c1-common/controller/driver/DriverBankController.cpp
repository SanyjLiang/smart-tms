#include "stdafx.h"
#include "DriverBankController.h"
#include "service/driver/DriverBankService.h"
#include "service/syslog/SysLogService.h"
#include <string>

DriverBankJsonVO::Wrapper DriverBankController::execQueryByDriverId(const DriverBankQuery::Wrapper& query,
	const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request)
{
	auto vo = DriverBankJsonVO::createShared();

	std::string param;
	if (query->driverId) param = "driverId=" + std::to_string(query->driverId.getValue(0));

	// 参数校验
	std::string errmsg = query->validata();
	if (errmsg != "")
	{
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = errmsg;
		SysLogService::write(payload, request,
			ZH_WORDS_GETTER("syslog.module.driver-bank"),
			ZH_WORDS_GETTER("syslog.content.driver-bank"),
			"/app/common/data-selection/query-driver-bank", "GET", param, 0,
			syslog::msg::kFailParamInvalid);
		return vo;
	}

	// 查数据并返回
	vo->success(DriverBankService().listByDriverId(query));

	SysLogService::write(payload, request,
		ZH_WORDS_GETTER("syslog.module.driver-bank"),
		ZH_WORDS_GETTER("syslog.content.driver-bank"),
		"/app/common/data-selection/query-driver-bank", "GET", param, 1);

	return vo;
}