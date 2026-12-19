#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/22 14:13:24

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
#ifndef _OIL_CARD_RECHARGE_CONTROLLER_
#define _OIL_CARD_RECHARGE_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/OilCardRechargeDTO.h"
#include "domain/vo/waybill/OilCardRechargeVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Waybill controller.
 * It holds the endpoint used by the client to submit an oil card recharge
 * application for a waybill. The oil card cost is split from the payable
 * settlement and is submitted here as an independent flow.
 */
class OilCardRechargeController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(OilCardRechargeController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.oil-card-recharge.summary"),
		oilCardRecharge,
		OilCardRechargeJsonVO::Wrapper,
		API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.oil-card-recharge.description");
	);
	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/oil-card-recharge", oilCardRecharge,
		BODY_DTO(OilCardRechargeDTO::Wrapper, dto),
		execOilCardRecharge(dto, authObject->getPayload()));
private:
	// Create the oil card recharge application of the waybill
	OilCardRechargeJsonVO::Wrapper execOilCardRecharge(const OilCardRechargeDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_OIL_CARD_RECHARGE_CONTROLLER_
