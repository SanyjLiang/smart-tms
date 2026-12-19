#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: bugui
 @Date: 2026/11/20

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
#ifndef _WAYBILLCONTROLLER_BUGUI_H_
#define _WAYBILLCONTROLLER_BUGUI_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/waybill/WaybillVoidDTO.h"
#include "domain/dto/waybill/PayableSettleDTO.h"
#include "domain/dto/waybill/FuelRechargeDTO.h"
#include "domain/vo/waybill/WaybillStatusVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Platform waybill interfaces: cancel, payable settlement and oil card recharge.
 */
class WaybillController_bugui : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillController_bugui);
public:
	// Cancel a waybill, its status becomes 50
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.void.summary"), voidWaybill,
		WaybillVoidJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/cancel", voidWaybill,
		BODY_DTO(WaybillVoidDTO::Wrapper, dto), executeVoidWaybill(dto, authObject->getPayload()));

	// Payable settlement: write the receiving bank and mark the waybill as paid
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.settle.summary"), settlePayable,
		PayableSettleJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/payable-settlement", settlePayable,
		BODY_DTO(PayableSettleDTO::Wrapper, dto), executeSettlePayable(dto, authObject->getPayload()));

	// Oil card recharge: create a recharge application for the waybill
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.recharge.summary"), rechargeOilCard,
		FuelRechargeJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/oil-card-recharge", rechargeOilCard,
		BODY_DTO(FuelRechargeDTO::Wrapper, dto), executeRechargeOilCard(dto, authObject->getPayload()));
private:
	// Cancel the waybill
	WaybillVoidJsonVO::Wrapper executeVoidWaybill(const WaybillVoidDTO::Wrapper& dto, const PayloadDTO& payload);
	// Submit the payable settlement of the waybill
	PayableSettleJsonVO::Wrapper executeSettlePayable(const PayableSettleDTO::Wrapper& dto, const PayloadDTO& payload);
	// Submit the oil card recharge application of the waybill
	FuelRechargeJsonVO::Wrapper executeRechargeOilCard(const FuelRechargeDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILLCONTROLLER_BUGUI_H_
