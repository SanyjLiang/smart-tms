#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Wudaotingfeng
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
#ifndef _BANK_CARD_EDIT_CONTROLLER_
#define _BANK_CARD_EDIT_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/driver/bankcard/edit/BankCardEditDTO.h"
#include "domain/vo/driver/bankcard/edit/BankCardEditVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver_bank.tag")

/**
 * Controller of the driver bank card add and modify interfaces.
 *
 * The driver id and the creator of the body are ignored: the service must
 * take them from the login identity of the authorization payload.
 */
class BankCardEditController : public oatpp::web::server::api::ApiController
{
	// Access declaration of the controller
	API_ACCESS_DECLARE(BankCardEditController);
public:
	// Add one bank card of the current driver
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver_bank.addsummary"), addBankCard, BankCardEditJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/driver/bank-card/add", addBankCard,
		BODY_DTO(BankCardEditDTO::Wrapper, dto), execAddBankCard(dto, authObject->getPayload()));

	// Modify one bank card of the current driver
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver_bank.modifysummary"), modifyBankCard, BankCardEditJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/driver/bank-card/modify", modifyBankCard,
		BODY_DTO(BankCardEditDTO::Wrapper, dto), execModifyBankCard(dto, authObject->getPayload()));

private:
	// Add one bank card
	BankCardEditJsonVO::Wrapper execAddBankCard(const BankCardEditDTO::Wrapper& dto, const PayloadDTO& payload);
	// Modify one bank card
	BankCardEditJsonVO::Wrapper execModifyBankCard(const BankCardEditDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_BANK_CARD_EDIT_CONTROLLER_
