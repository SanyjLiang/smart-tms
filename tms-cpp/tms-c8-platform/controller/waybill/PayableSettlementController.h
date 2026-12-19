#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/21 22:05:22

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
#ifndef _PAYABLE_SETTLEMENT_CONTROLLER_
#define _PAYABLE_SETTLEMENT_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/PayableSettlementDTO.h"
#include "domain/vo/waybill/PayableSettlementVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Waybill controller.
 * It holds the endpoint used by the client to submit the payable settlement
 * of a waybill: the receiving bank, the account name and the bank account are
 * filled in the settlement form and written back by this endpoint.
 */
class PayableSettlementController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(PayableSettlementController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.payable-settlement.summary"),
		payableSettlement,
		PayableSettlementJsonVO::Wrapper,
		API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.payable-settlement.description");
	);
	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/waybill/payable-settlement", payableSettlement,
		BODY_DTO(PayableSettlementDTO::Wrapper, dto),
		execPayableSettlement(dto, authObject->getPayload()));
private:
	// Submit the payable settlement of the waybill
	PayableSettlementJsonVO::Wrapper execPayableSettlement(const PayableSettlementDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_PAYABLE_SETTLEMENT_CONTROLLER_
