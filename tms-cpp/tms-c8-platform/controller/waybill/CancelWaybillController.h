#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/21 21:29:29

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _CANCEL_WAYBILL_CONTROLLER_
#define _CANCEL_WAYBILL_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/CancelWaybillDTO.h"
#include "domain/vo/waybill/CancelWaybillVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Waybill controller.
 * It holds the endpoint used by the client to cancel a waybill which has not
 * been cancelled yet.
 */
class CancelWaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CancelWaybillController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.cancel.summary"),
		cancelWaybill,
		CancelWaybillJsonVO::Wrapper,
		API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.cancel.description");
	);
	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/cancel", cancelWaybill,
		BODY_DTO(CancelWaybillDTO::Wrapper, dto),
		execCancelWaybill(dto, authObject->getPayload()));
private:
	// Set the waybill status to cancelled
	CancelWaybillJsonVO::Wrapper execCancelWaybill(const CancelWaybillDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_CANCEL_WAYBILL_CONTROLLER_
