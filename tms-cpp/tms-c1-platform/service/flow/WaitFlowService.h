#pragma once
#ifndef _WAIT_FLOW_SERVICE_
#define _WAIT_FLOW_SERVICE_
#include "domain/vo/flow/WaitFlowVO.h"
#include "domain/query/flow/WaitFlowQuery.h"
#include "domain/dto/flow/WaitFlowDTO.h"

class WaitFlowService
{
public:
	// 待审批列表：条件 + 分页，员工和企业来自 token
	WaitFlowPageDTO::Wrapper listPending(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId);
	// 审核提交，失败返回 nullptr
	ApprovalAuditResultDTO::Wrapper audit(const FlowAuditDTO::Wrapper& dto, int64_t enterpriseId, int64_t employeeId);
};
#endif