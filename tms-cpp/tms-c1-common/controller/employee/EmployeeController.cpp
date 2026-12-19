#include "stdafx.h"
#include "EmployeeController.h"
#include "service/employee/EmployeeService.h"
#include "service/syslog/SysLogService.h"
#include <string>

EmployeeSelectJsonVO::Wrapper EmployeeController::execListEmployee(const EmployeeSelectQuery::Wrapper& query,
	const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request)
{
	auto vo = EmployeeSelectJsonVO::createShared();

	std::string param;
	if (query->departmentId) param += "departmentId=" + std::to_string(query->departmentId.getValue(0));
	if (query->actualName && !query->actualName->empty())
	{
		if (!param.empty()) param += "&";
		param += "actualName=" + query->actualName.getValue("");
	}

	// 两个条件都可选
	std::string errmsg = query->validata();
	if (errmsg != "")
	{
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = errmsg;
		SysLogService::write(payload, request,
			ZH_WORDS_GETTER("syslog.module.employee"),
			ZH_WORDS_GETTER("syslog.content.employee"),
			"/app/common/data-selection/query-employee", "GET", param, 0,
			syslog::msg::kFailParamInvalid);
		return vo;
	}

	// 查数据并返回
	vo->success(EmployeeService().listByCondition(query));

	SysLogService::write(payload, request,
		ZH_WORDS_GETTER("syslog.module.employee"),
		ZH_WORDS_GETTER("syslog.content.employee"),
		"/app/common/data-selection/query-employee", "GET", param, 1);

	return vo;
}