#include "stdafx.h"
#include "WaitFlowController.h"
#include "service/flow/WaitFlowService.h"
#include <string>

// token 里的用户编号转员工id
static int64_t employeeIdFromPayload(const PayloadDTO& payload)
{
	std::string id = payload.getId();
	if (id.empty()) return 0;
	try { return std::stoll(id); } catch (...) { return 0; }
}

WaitFlowPageJsonVO::Wrapper WaitFlowController::execQueryPending(const WaitFlowQuery::Wrapper& query, const PayloadDTO& payload)
{
	auto vo = WaitFlowPageJsonVO::createShared();

	std::string errmsg = query->validate();
	if (errmsg != "")
	{
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = errmsg;
		return vo;
	}

	// 员工和企业都从 token 取，前端不传
	int64_t employeeId = employeeIdFromPayload(payload);
	vo->success(WaitFlowService().listPending(query, payload.getEnterpriseId(), employeeId));

	return vo;
}

ApprovalAuditJsonVO::Wrapper WaitFlowController::execAudit(const FlowAuditDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto vo = ApprovalAuditJsonVO::createShared();

	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		vo->init(nullptr, RS_PARAMS_INVALID);
		vo->message = errmsg;
		return vo;
	}

	int64_t employeeId = employeeIdFromPayload(payload);
	auto result = WaitFlowService().audit(dto, payload.getEnterpriseId(), employeeId);
	if (!result)
	{
		// 任务已被处理 / 状态已变更
		vo->init(nullptr, RS_FAIL);
		vo->message = "audit failed, the task may be handled already";
		return vo;
	}

	vo->success(result);
	return vo;
}