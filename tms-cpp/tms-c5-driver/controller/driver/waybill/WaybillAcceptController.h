#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: PiPi
 @Date: 2026/11/28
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
#ifndef _WAYBILL_ACCEPT_CONTROLLER_
#define _WAYBILL_ACCEPT_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/driver/waybill/WaybillStatusDTO.h"
#include "domain/vo/driver/waybill/WaybillStatusVO.h"
#include "domain/dto/PayloadDTO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("driver-waybill.tag")
/**
 * Controller of the "accept a waybill" interface.
 *
 * The state transition is waiting for accept (10) to transporting (20): the service updates
 * t_waybill.waybill_status of the current driver waybill, the request is
 * rejected when the waybill is not waiting for that driver.
 */
class WaybillAcceptController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillAcceptController);
public:
	// Accept one waybill
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver-waybill.accept.summary"), acceptWaybill,
		WaybillStatusJsonVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("driver-waybill.accept.description");
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/accept", acceptWaybill,
		BODY_DTO(WaybillAcceptDTO::Wrapper, dto), execAcceptWaybill(dto, authObject->getPayload()));
private:
	WaybillStatusJsonVO::Wrapper execAcceptWaybill(const WaybillAcceptDTO::Wrapper& dto, const PayloadDTO& authPayload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_WAYBILL_ACCEPT_CONTROLLER_
