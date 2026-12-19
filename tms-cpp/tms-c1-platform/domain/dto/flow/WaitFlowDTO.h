#pragma once
#ifndef _WAITEFLOW_DTO_H_
#define _WAITEFLOW_DTO_H_


#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 待审批卡片基础字段
 */
class WaitFlowDTO : public oatpp::DTO
{
	DTO_INIT(WaitFlowDTO, DTO);
	// 流程实例ID
	DTO_FIELD(UInt64, instanceId);
	DTO_FIELD_INFO(instanceId) { info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId"); }
	// 审核类型
	DTO_FIELD(Int32, flowType);
	DTO_FIELD_INFO(flowType) { info->description = ZH_WORDS_GETTER("flow-approval.field.flowType"); }
	// 实例审批状态
	DTO_FIELD(Int32, auditStatus);
	DTO_FIELD_INFO(auditStatus) { info->description = ZH_WORDS_GETTER("flow-approval.field.auditStatus"); }
	// 当前任务ID，审核时必须回传
	DTO_FIELD(UInt64, currentTaskId);
	DTO_FIELD_INFO(currentTaskId) { info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskId"); }
	// 当前节点名称
	DTO_FIELD(String, currentTaskName);
	DTO_FIELD_INFO(currentTaskName) { info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskName"); }
	// 当前处理人名称
	DTO_FIELD(String, currentHandlerNames);
	DTO_FIELD_INFO(currentHandlerNames) { info->description = ZH_WORDS_GETTER("flow-approval.field.currentHandlerNames"); }
	// 提交时间
	DTO_FIELD(String, createTime);
	DTO_FIELD_INFO(createTime) { info->description = ZH_WORDS_GETTER("flow-approval.field.createTime"); }
};

/**
 * 卡片摘要行，label + value
 */
class ApprovalSummaryFieldDTO : public oatpp::DTO
{
	DTO_INIT(ApprovalSummaryFieldDTO, DTO);
	// 字段名，如"运单号"
	DTO_FIELD(String, label);
	// 字段值
	DTO_FIELD(String, value);
};

/**
 * 待审批列表项
 */
class WaitFlowListDTO : public WaitFlowDTO
{
	DTO_INIT(WaitFlowListDTO, WaitFlowDTO);
	// 提交人姓名
	DTO_FIELD(String, initiatorName);
	DTO_FIELD_INFO(initiatorName) { info->description = ZH_WORDS_GETTER("flow-approval.field.initiatorName"); }
	// 卡片摘要字段，按类型不同
	DTO_FIELD(List<ApprovalSummaryFieldDTO::Wrapper>, summaryFields);
	DTO_FIELD_INFO(summaryFields) { info->description = ZH_WORDS_GETTER("flow-approval.field.summaryFields"); }
};

/**
 * 待审批分页对象
 */
class WaitFlowPageDTO : public PageDTO<WaitFlowListDTO::Wrapper>
{
	DTO_INIT(WaitFlowPageDTO, PageDTO<WaitFlowListDTO::Wrapper>);
};

/**
 * 审核入参
 */
class FlowAuditDTO : public oatpp::DTO
{
	DTO_INIT(FlowAuditDTO, DTO);
	// 流程实例ID
	DTO_FIELD(UInt64, instanceId);
	// 当前任务ID
	DTO_FIELD(UInt64, currentTaskId);
	// 审核决定：3通过 4驳回
	DTO_FIELD(Int32, auditStatus);
	// 审核备注
	DTO_FIELD(String, auditRemark) = "";
	// 扩展数据JSON，默认{}
	DTO_FIELD(String, extData) = "{}";

public:
	std::string validate()
	{
		if (!instanceId || instanceId.getValue(0) == 0) return "instanceId is required";
		if (!currentTaskId || currentTaskId.getValue(0) == 0) return "currentTaskId is required";
		int status = auditStatus ? auditStatus.getValue(0) : 0;
		if (status != 3 && status != 4) return "auditStatus must be 3 or 4";
		std::string remark = auditRemark.getValue("");
		if (status == 4 && remark.empty()) return "auditRemark is required when rejected";
		return "";
	}
};

/**
 * 审核结果
 */
class ApprovalAuditResultDTO : public oatpp::DTO
{
	DTO_INIT(ApprovalAuditResultDTO, DTO);
	// 流程实例ID
	DTO_FIELD(UInt64, instanceId);
	// 已保存的审核决定
	DTO_FIELD(Int32, submittedAuditStatus);
	// 是否已保存
	DTO_FIELD(Boolean, persisted) = false;
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAITEFLOW_DTO_H_