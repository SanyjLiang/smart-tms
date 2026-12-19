#pragma once
/*
 Copyright Zero One Star. All rights reserved.

Controller: platform car-cost (3 endpoints).
   1. GET  /car/cost/tabulation/page       (condition + paging, query params)
   2. GET  /car/cost/tabulation/detail     (moduleId + moduleType, query params)
   3. POST /car/cost/tabulation/audit      (tabulationId + auditStatus + auditRemark)

Follows the arch-cpp-sample pattern (see the course video):
   API_ACCESS_DECLARE + API_DEF_ENDPOINT_INFO_*_AUTH + API_HANDLER_ENDPOINT_*_AUTH
All three *_AUTH macros are required: INFO adds the bearer_auth lock in Swagger,
HANDLER injects the AUTHORIZATION param for JWT verification. Missing one causes a startup assert.

All three endpoints are backed by CarCostTabulationService + CarCostTabulationDAO.
The audit endpoint writes the tabulation and its detail row in one transaction.
*/
#ifndef _CAR_COST_TABULATION_CONTROLLER_
#define _CAR_COST_TABULATION_CONTROLLER_

#include "domain/query/CarCostTabulationQuery.h"
#include "domain/query/CarCostTabulationDetailQuery.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/JsonVO.h"
#include "domain/vo/NoDataJsonVO.h"
#include "domain/vo/CarCostTabulationPageJsonVO.h"
#include "domain/vo/CarCostTabulationDetailJsonVO.h"
#include "domain/dto/CarCostTabulationAuditDTO.h"
#include "domain/do/OilCardEnterpriseDO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("cost.tag")

class CarCostTabulationController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CarCostTabulationController);

public:
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("cost.list.summary"), queryPage,
		CarCostTabulationPageJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(CarCostTabulationQuery);
		info->description = ZH_WORDS_GETTER("cost.list.description"););
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/car/cost/tabulation/page", queryPage,
		CarCostTabulationQuery,
		execQueryPage(query));

	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("cost.detail.summary"), queryDetail,
		CarCostTabulationDetailJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(CarCostTabulationDetailQuery);
		info->description = ZH_WORDS_GETTER("cost.detail.description"););
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/car/cost/tabulation/detail", queryDetail,
		CarCostTabulationDetailQuery,
		execQueryDetail(query));

	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("cost.audit.summary"), audit,
		NoDataJsonVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("cost.audit.description"););
	// ENDPOINT (not the shorthand macro) is required here: the audit handler must
	// receive both the JWT payload and the raw request so the syslog record can
	// carry operator identity, token and IP/User-Agent.
	ENDPOINT(API_M_POST, "/car/cost/tabulation/audit", audit,
		BODY_DTO(Object<CarCostTabulationAuditDTO>, auditDTO),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request))
	{
		API_HANDLER_RESP_VO(execAudit(auditDTO, authObject->getPayload(), request));
	}

private:
	CarCostTabulationPageJsonVO::Wrapper execQueryPage(const CarCostTabulationQuery::Wrapper& query);
	CarCostTabulationDetailJsonVO::Wrapper execQueryDetail(const CarCostTabulationDetailQuery::Wrapper& query);
	NoDataJsonVO::Wrapper execAudit(const Object<CarCostTabulationAuditDTO>& auditDTO,
		const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_CAR_COST_TABULATION_CONTROLLER_
