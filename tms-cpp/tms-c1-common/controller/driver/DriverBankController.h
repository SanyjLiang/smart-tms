#pragma once
#ifndef _DRIVER_BANK_CONTROLLER_H_
#define _DRIVER_BANK_CONTROLLER_H_




#include "domain/dto/driver/DriverBankDTO.h"
#include "domain/query/driver/DriverBankQuery.h"
#include "domain/vo/driver/DriverBankVO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("dataSelection.tags.t1")

class DriverBankController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DriverBankController);
public:
	ENDPOINT_INFO(queryBankList) {
		// 接口标题
		info->summary = ZH_WORDS_GETTER("driver.summary");
		// 默认授权参数
		API_DEF_ADD_AUTH();
		info->addTag(API_TAG);
		info->addResponse<oatpp::Object<DriverBankJsonVO>>(Status::CODE_200, "application/json");
		info->queryParams.add<oatpp::Int64>("driverId").description = ZH_WORDS_GETTER("driver.id");
		info->queryParams["driverId"].required = true;
		info->queryParams["driverId"].addExample("default", oatpp::Int64(12));
		}
	// C8 契约：GET /app/common/data-selection/query-driver-bank?driverId=
	ENDPOINT(API_M_GET, "/app/common/data-selection/query-driver-bank", queryBankList,QUERIES(QueryParams, queryParams),
		REQUEST(std::shared_ptr<IncomingRequest>, request),
		API_HANDLER_AUTH_PARAME)
	{
		API_HANDLER_QUERY_PARAM(bankQuery, DriverBankQuery, queryParams);
		API_HANDLER_RESP_VO(execQueryByDriverId(bankQuery, authObject->getPayload(), request));

	}
private:
	DriverBankJsonVO::Wrapper execQueryByDriverId(const DriverBankQuery::Wrapper& query,
		const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request);

};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif