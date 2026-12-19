#include "stdafx.h"
#include "WaitFlowService.h"
#include "dao/flow/WaitFlowDAO.h"

// 扩展字段转摘要行，空的不放进数组
static void addSummary(const WaitFlowListDTO::Wrapper& dto, const std::string& label, const std::string& value)
{
	if (label.empty() || value.empty()) return;
	auto field = ApprovalSummaryFieldDTO::createShared();
	field->label = label;
	field->value = value;
	dto->summaryFields->push_back(field);
}

WaitFlowPageDTO::Wrapper WaitFlowService::listPending(const WaitFlowQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId)
{
	auto pages = WaitFlowPageDTO::createShared();
	pages->pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
	pages->pageSize  = query->pageSize  ? query->pageSize.getValue(10) : 10;

	WaitFlowDAO dao;

	// 没有数据也要返回空壳，不能返回 nullptr
	uint64_t total = dao.count(query, enterpriseId, employeeId);
	if (total <= 0) return pages;
	pages->total = total;
	pages->calcPages();

	std::list<WaitFlowDO> rows = dao.selectWithPage(query, enterpriseId, employeeId);
	for (WaitFlowDO& sub : rows)
	{
		auto dto = WaitFlowListDTO::createShared();

		// 主键在 DO 里是 string，转 UInt64 前先判空
		dto->instanceId    = sub.getInstanceIdPtr()    ? std::stoull(sub.getInstanceId())    : 0;
		dto->currentTaskId = sub.getCurrentTaskIdPtr() ? std::stoull(sub.getCurrentTaskId()) : 0;
		dto->flowType      = sub.getFlowTypePtr()      ? sub.getFlowType()      : 0;
		dto->auditStatus   = sub.getAuditStatusPtr()   ? sub.getAuditStatus()   : 0;

		dto->currentTaskName     = sub.getCurrentTaskName();
		dto->currentHandlerNames = sub.getCurrentHandlerNames();
		dto->createTime          = sub.getCreateTime();
		dto->initiatorName       = sub.getInitiatorName();

		// 5 组扩展字段按 label/value 打包
		dto->summaryFields = oatpp::List<ApprovalSummaryFieldDTO::Wrapper>::createShared();
		addSummary(dto, sub.getExtendFieldName1(), sub.getExtendField1());
		addSummary(dto, sub.getExtendFieldName2(), sub.getExtendField2());
		addSummary(dto, sub.getExtendFieldName3(), sub.getExtendField3());
		addSummary(dto, sub.getExtendFieldName4(), sub.getExtendField4());
		addSummary(dto, sub.getExtendFieldName5(), sub.getExtendField5());

		pages->addData(dto);
	}
	return pages;
}

ApprovalAuditResultDTO::Wrapper WaitFlowService::audit(const FlowAuditDTO::Wrapper& dto, int64_t enterpriseId, int64_t employeeId)
{
	(void)employeeId;   // 最小实现不按处理人校验

	if (!dto->instanceId || !dto->currentTaskId || !dto->auditStatus) return nullptr;

	const std::string instanceId = std::to_string(dto->instanceId.getValue(0));
	const std::string taskId     = std::to_string(dto->currentTaskId.getValue(0));
	const int32_t     status     = dto->auditStatus.getValue(0);
	const std::string remark     = dto->auditRemark.getValue("");

	WaitFlowDAO dao;

	// 任务没改到 = 已被处理 / 任务已变更
	if (dao.finishInstanceTask(instanceId, taskId, enterpriseId, status, remark) != 1) return nullptr;
	dao.updateInstanceStatus(instanceId, status);

	auto result = ApprovalAuditResultDTO::createShared();
	result->instanceId           = dto->instanceId;
	result->submittedAuditStatus = status;
	result->persisted            = true;
	return result;
}