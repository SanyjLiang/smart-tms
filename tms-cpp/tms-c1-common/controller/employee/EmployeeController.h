#pragma once
#ifndef _EMPLOYEE_CONTROLLER_H_
#define _EMPLOYEE_CONTROLLER_H_

#include "domain/dto/employee/EmployeeDTO.h"
#include "domain/query/employee/EmployeeQuery.h"
#include "domain/vo/employee/EmployeeVO.h"
#include "domain/dto/PayloadDTO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("dataSelection.tags.t1")

class EmployeeController : public oatpp::web::server::api::ApiController {
	API_ACCESS_DECLARE(EmployeeController);
public:
	ENDPOINT_INFO(listEmployee) {
		info->summary = ZH_WORDS_GETTER("employee.summary");
		API_DEF_ADD_AUTH();
		info->addTag(API_TAG);
		info->addResponse<oatpp::Object<EmployeeSelectJsonVO>>(Status::CODE_200, "application/json");
		info->queryParams.add<oatpp::Int64>("departmentId").description = ZH_WORDS_GETTER("dataSelection.employee.departmentId");
		info->queryParams["departmentId"].required = false;
		info->queryParams.add<oatpp::String>("actualName").description = ZH_WORDS_GETTER("dataSelection.employee.actualName");
		info->queryParams["actualName"].required = false;
	}
	// C8 ∆ΩÃ®∆ı‘º£∫GET /app/common/data-selection/query-employee?departmentId=&actualName=
	ENDPOINT(API_M_GET, "/app/common/data-selection/query-employee", listEmployee,
		QUERIES(QueryParams, queryParams),
		REQUEST(std::shared_ptr<IncomingRequest>, request),
		API_HANDLER_AUTH_PARAME)
	{
		API_HANDLER_QUERY_PARAM(query, EmployeeSelectQuery, queryParams);
		API_HANDLER_RESP_VO(execListEmployee(query, authObject->getPayload(), request));
	}
private:
	EmployeeSelectJsonVO::Wrapper execListEmployee(const EmployeeSelectQuery::Wrapper& query,
		const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif