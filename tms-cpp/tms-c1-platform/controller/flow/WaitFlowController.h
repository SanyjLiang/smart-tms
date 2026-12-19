#pragma once
#ifndef _WAITEFLOW_CONTROLLER_H_
#define _WAITEFLOW_CONTROLLER_H_


#include "domain/query/flow/WaitFlowQuery.h"
#include "domain/vo/flow/WaitFlowVO.h"
#include "domain/dto/PayloadDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

class WaitFlowController : public oatpp::web::server::api::ApiController {
	API_ACCESS_DECLARE(WaitFlowController);
public:

	// 待审批列表（C8 契约：条件 + 分页）
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("flow-approval.pending.summary"), queryPending, WaitFlowQuery, WaitFlowPageJsonVO::Wrapper, ZH_WORDS_GETTER("flow-approval.tag"))
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/flow-approval/query-pending", queryPending, WaitFlowQuery, execQueryPending(query, authObject->getPayload()))

	// 审核（C8 契约：通过/驳回 + 备注 + currentTaskId）
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("flow-approval.audit.summary"), auditApproval, ApprovalAuditJsonVO::Wrapper, ZH_WORDS_GETTER("flow-approval.tag"))
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/flow-approval/audit", auditApproval, BODY_DTO(FlowAuditDTO::Wrapper, dto), execAudit(dto, authObject->getPayload()))
private:
	WaitFlowPageJsonVO::Wrapper execQueryPending(const WaitFlowQuery::Wrapper& query, const PayloadDTO& payload);
	ApprovalAuditJsonVO::Wrapper execAudit(const FlowAuditDTO::Wrapper& dto, const PayloadDTO& payload);
};


#include OATPP_CODEGEN_END(ApiController)
#endif