#pragma once
#ifndef _COMPLETE_WAYBILL_CONTROLLER_
#define _COMPLETE_WAYBILL_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/CompleteWaybillDTO.h"
#include "domain/vo/waybill/CompleteWaybillVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class CompleteWaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CompleteWaybillController);
public:
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.complete.summary"),
		completeWaybill,
		CompleteWaybillJsonVO::Wrapper,
		API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.complete.description");
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_POST, "/app/platform/waybill/complete", completeWaybill,
		BODY_DTO(CompleteWaybillDTO::Wrapper, dto),
		execCompleteWaybill(dto, authObject->getPayload()));
private:
	CompleteWaybillJsonVO::Wrapper execCompleteWaybill(
		const CompleteWaybillDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_COMPLETE_WAYBILL_CONTROLLER_
