#pragma once
#ifndef _WAITEFLOW_VO_H_
#define _WAITEFLOW_VO_H_
#include "../../GlobalInclude.h"
#include "../../dto/flow/WaitFlowDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 待审批分页响应
 */
class WaitFlowPageJsonVO : public JsonVO<WaitFlowPageDTO::Wrapper>
{
	DTO_INIT(WaitFlowPageJsonVO, JsonVO<WaitFlowPageDTO::Wrapper>);
public:
	WaitFlowPageJsonVO() {
		this->data = {};
	}
};

/**
 * 审核结果响应
 */
class ApprovalAuditJsonVO : public JsonVO<ApprovalAuditResultDTO::Wrapper>
{
	DTO_INIT(ApprovalAuditJsonVO, JsonVO<ApprovalAuditResultDTO::Wrapper>);
public:
	ApprovalAuditJsonVO() {
		this->data = {};
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif