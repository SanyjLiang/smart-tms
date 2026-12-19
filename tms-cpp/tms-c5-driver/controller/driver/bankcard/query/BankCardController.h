#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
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
#ifndef _BANKCARDCONTROLLER_H_
#define _BANKCARDCONTROLLER_H_

#include "domain/vo/driver/bankcard/query/BankCardVO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("bankcard.tag")

class BankCardController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(BankCardController);
public:
	// Get the bank card list of the current driver
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("bankcard.query-list.summary"), queryBankCardList,
		BankCardListJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/platform/driver/bank-card/query-all", queryBankCardList,
		executeQueryList(authObject->getPayload()));

	// Get one bank card
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("bankcard.query-one.summary"), queryBankCardOne, BankCardJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int64, "bankCardId", ZH_WORDS_GETTER("bankcard.field.bankCardId"), 1L, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/platform/driver/bank-card/query-one", queryBankCardOne, QUERY(Int64, bankCardId), executeQueryOne(bankCardId, authObject->getPayload()));

private:
	BankCardListJsonVO::Wrapper executeQueryList(const PayloadDTO& payload);
	BankCardJsonVO::Wrapper executeQueryOne(const Int64& bankCardId, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_BANKCARDCONTROLLER_H_
