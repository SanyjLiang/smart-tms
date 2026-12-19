/*
 Copyright Zero One Star. All rights reserved.

Controller implementation: platform car-cost.
execQueryPage and execQueryDetail validate the query and delegate to
CarCostTabulationService. execAudit still returns sample data (not implemented yet).
*/
#include "stdafx.h"
#include "CarCostTabulationController.h"
#include "service/expense/CarCostTabulationService.h"
#include "controller/ApiDeclarativeServicesHelper.h"

namespace
{
	// Syslog DataTracer codes, same scheme as driverController / WaybillController.
	constexpr int32_t BUSINESS_TYPE_CAR_COST = 3;  // Self-owned vehicle cost document
	constexpr int32_t OPERATE_TYPE_AUDIT = 4;      // Audit
	constexpr int32_t OPERATOR_TYPE_EMPLOYEE = 1;  // Employee operator
}

CarCostTabulationPageJsonVO::Wrapper
CarCostTabulationController::execQueryPage(const CarCostTabulationQuery::Wrapper& query)
{
	auto vo = CarCostTabulationPageJsonVO::createShared();

	// bizType is the front-end standard name of moduleType; when supplied it wins
	const int32_t bizType = query->bizType.getValue(0);
	if (bizType > 0)
	{
		query->moduleType = bizType;
	}
	// module type selects the detail table, anything outside 1..6 is rejected
	const int32_t moduleType = query->moduleType.getValue(0);
	if (moduleType < 1 || moduleType > 6)
	{
		vo->setStatus(RS_PARAMS_INVALID);
		return vo;
	}
	// audit status enum: 1 pending, 2 approved, 3 rejected
	const int32_t auditStatus = query->auditStatus.getValue(0);
	if (auditStatus < 1 || auditStatus > 3)
	{
		vo->setStatus(RS_PARAMS_INVALID);
		return vo;
	}

	// normalize paging so the DAO never receives zero or a huge page size
	uint64_t pageIndex = query->pageIndex.getValue(0);
	uint64_t pageSize = query->pageSize.getValue(0);
	if (pageIndex < 1) pageIndex = 1;
	if (pageIndex > 1000000) pageIndex = 1000000;
	if (pageSize < 1) pageSize = 10;
	if (pageSize > 100) pageSize = 100;
	query->pageIndex = pageIndex;
	query->pageSize = pageSize;

	// guard the fuzzy filter against very long input
	std::string keywords = query->keywords.getValue("");
	if (keywords.size() > 50)
	{
		keywords = keywords.substr(0, 50);
	}
	query->keywords = keywords;

	vo->success(CarCostTabulationService().queryPage(query));
	return vo;
}

CarCostTabulationDetailJsonVO::Wrapper
CarCostTabulationController::execQueryDetail(const CarCostTabulationDetailQuery::Wrapper& query)
{
	auto vo = CarCostTabulationDetailJsonVO::createShared();

	// module id is the key of the detail row, module type selects the detail table
	const int64_t moduleId = query->moduleId.getValue(0);
	const int32_t moduleType = query->moduleType.getValue(0);
	if (moduleId <= 0 || moduleType < 1 || moduleType > 6)
	{
		vo->setStatus(RS_PARAMS_INVALID);
		return vo;
	}

	vo->success(CarCostTabulationService().queryDetail(query));
	return vo;
}

NoDataJsonVO::Wrapper
CarCostTabulationController::execAudit(const Object<CarCostTabulationAuditDTO>& auditDTO,
	const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request)
{
	auto vo = NoDataJsonVO::createShared();

	if (!auditDTO || !auditDTO->tabulationId || !auditDTO->auditStatus) {
		vo->init(RS_PARAMS_INVALID);
		return vo;
	}

	// The primary key must be a real positive id.
	const int64_t tabulationId = auditDTO->tabulationId.getValue(0);
	if (tabulationId <= 0) {
		vo->init(RS_PARAMS_INVALID);
		return vo;
	}

	// Only two terminal states are allowed: 2 approved, 3 rejected.
	const int32_t status = auditDTO->auditStatus.getValue(0);
	if (status != 2 && status != 3) {
		vo->init(RS_PARAMS_INVALID);
		return vo;
	}

	// The remark column is varchar(200); a rejection must carry a reason.
	const std::string remark = auditDTO->auditRemark.getValue("");
	if (remark.size() > 200 || (status == 3 && remark.empty())) {
		vo->init(RS_PARAMS_INVALID);
		return vo;
	}

	// Delegate to the service: database state machine allows 1 -> 2/3 only.
	const int result = CarCostTabulationService().audit(auditDTO);
	const bool ok = result > 0;

	// Write the syslog record through the declarative SyslogApiClient.
	// This is wrapped in try-catch so a logging failure never breaks the audit result.
	try
	{
		API_CLIENT_CREATE(client, mapper, SyslogApiClient, "syslog");

		// Human-readable audit result: 2 approved, 3 rejected.
		const std::string auditResult = (status == 2)
			? ZH_WORDS_GETTER("cost.log.audit-approved")
			: ZH_WORDS_GETTER("cost.log.audit-rejected");
		// Readable content: audited row id + result + optional remark.
		std::string content = ZH_WORDS_GETTER("cost.log.audit-content")
			+ std::to_string(tabulationId)
			+ ZH_WORDS_GETTER("cost.log.audit-result") + auditResult;
		if (!remark.empty())
		{
			content += ZH_WORDS_GETTER("cost.log.audit-remark") + remark;
		}

		auto logBody = OperatorLogAddDTO::createShared();
		logBody->operateUserId = std::stoll(payload.getId());
		logBody->operateUserName = oatpp::String(payload.getUsername());
		logBody->enterpriseId = payload.getEnterpriseId();
		logBody->module = oatpp::String(ZH_WORDS_GETTER("cost.log.module"));
		logBody->content = oatpp::String(content);
		logBody->url = oatpp::String("/car/cost/tabulation/audit");
		logBody->method = oatpp::String("POST");
		logBody->param = oatpp::String("{\"tabulationId\":" + std::to_string(tabulationId)
			+ ",\"auditStatus\":" + std::to_string(status) + "}");
		logBody->successFlag = ok ? 1 : 0;
		logBody->ip = request->getHeader("X-Real-IP");
		logBody->userAgent = request->getHeader("User-Agent");
		if (!ok)
		{
			logBody->failReason = oatpp::String(ZH_WORDS_GETTER("cost.log.audit-fail"));
		}
		client->addOperatorLog(payload.getToken(), logBody);

		// Business document tracer: only when the audit really changed a row.
		if (ok)
		{
			auto tracer = DataTracerDTO::createShared();
			tracer->businessId = oatpp::Int64(tabulationId);
			tracer->businessType = oatpp::Int32(BUSINESS_TYPE_CAR_COST);
			tracer->businessTypeDesc = oatpp::String(ZH_WORDS_GETTER("syslog.type.business.car-cost"));
			tracer->operateType = oatpp::Int32(OPERATE_TYPE_AUDIT);
			tracer->operateTypeDesc = oatpp::String(ZH_WORDS_GETTER("syslog.type.operate.audit"));
			tracer->operateContent = oatpp::String(content);
			tracer->operatorId = oatpp::Int64(std::stoll(payload.getId()));
			tracer->operatorName = oatpp::String(payload.getUsername());
			tracer->operatorType = oatpp::Int32(OPERATOR_TYPE_EMPLOYEE);
			tracer->operatorTypeDesc = oatpp::String(ZH_WORDS_GETTER("syslog.type.operator.employee"));
			tracer->ip = request->getHeader("X-Real-IP");
			tracer->userAgent = request->getHeader("User-Agent");
			client->saveOperateRecord(payload.getToken(), tracer);
		}
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("CostSyslog", "write syslog failed: %s", e.what());
	}

	if (!ok) {
		// 0 means the row is missing or was already audited, -1 a db error.
		vo->init(RS_FAIL);
		return vo;
	}

	vo->init(RS_SUCCESS);
	return vo;
}
