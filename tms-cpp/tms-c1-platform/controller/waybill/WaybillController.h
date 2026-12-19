#pragma once
#ifndef _WAYBILL_CONTROLLER_H_
#define _WAYBILL_CONTROLLER_H_

#include "domain/vo/waybill/WaybillCostVO.h"
#include "domain/dto/waybill/WaybillCostUpdateDTO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class WaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillController);
public:
	// 获取运单费用
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.query-cost.summary"),
		queryWaybillCosts,
		WaybillCostSummaryJsonVO::Wrapper,
		API_TAG,
		API_DEF_ADD_QUERY_PARAMS(UInt64, "waybillId",
			ZH_WORDS_GETTER("waybill.field.waybillId"), 1900000000000000001, true);
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_GET, "/app/platform/waybill/query-cost", queryWaybillCosts,
		QUERY(UInt64, waybillId),
		execQueryWaybillCosts(waybillId, authObject->getPayload()));

	// 修改运单费用
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.modify-cost.summary"),
		modifyWaybillCosts,
		WaybillCostResultJsonVO::Wrapper,
		API_TAG);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_POST, "/app/platform/waybill/modify-cost", modifyWaybillCosts,
		BODY_DTO(WaybillCostUpdateDTO::Wrapper, dto),
		execModifyWaybillCosts(dto, authObject->getPayload()));

private:
	WaybillCostSummaryJsonVO::Wrapper execQueryWaybillCosts(
		const UInt64& waybillId, const PayloadDTO& payload);
	WaybillCostResultJsonVO::Wrapper execModifyWaybillCosts(
		const WaybillCostUpdateDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_WAYBILL_CONTROLLER_H_
