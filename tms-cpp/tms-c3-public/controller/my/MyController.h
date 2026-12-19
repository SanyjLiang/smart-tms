#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/12/12 22:00:00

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
#ifndef _MY_CONTROLLER_
#define _MY_CONTROLLER_

#include "ApiHelper.h"
#include "Macros.h"
#include "ServerInfo.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/my/AgreementDTO.h"
#include "domain/dto/my/FeedbackSubmitDTO.h"
#include "domain/dto/my/ContactCustomerSubmitDTO.h"
#include "domain/vo/my/AgreementVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("my.tags.t1")

class MyController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(MyController);
public:
	// Query user agreement, path follows the c8 group contract
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.query-user-agreement.summary"),
		queryUserAgreement, AgreementJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/common/mine/query-user-agreement",
		queryUserAgreement, execQueryUserAgreement());

	// Query privacy policy, path follows the c8 group contract
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.query-privacy-agreement.summary"),
		queryPrivacyAgreement, AgreementJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/common/mine/query-privacy-policy",
		queryPrivacyAgreement, execQueryPrivacyAgreement());

	// Submit feedback, request body and response follow the c8 group contract
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.add-feedback.summary"),
		addFeedback, StringJsonVO::Wrapper, API_TAG,
		info->addConsumes<FeedbackSubmitDTO::Wrapper>("application/json"););
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-feedback", addFeedback,
		BODY_DTO(FeedbackSubmitDTO::Wrapper, dto), execAddFeedback(dto, authObject->getPayload()));

	// Submit contact customer message, path follows the c8 group contract
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.add-customer-service.summary"),
		addCustomerService, StringJsonVO::Wrapper, API_TAG,
		info->addConsumes<ContactCustomerSubmitDTO::Wrapper>("application/json"););
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-customer-service", addCustomerService,
		BODY_DTO(ContactCustomerSubmitDTO::Wrapper, dto),
		execAddCustomerService(dto, authObject->getPayload()));

private:
	// Query user agreement
	AgreementJsonVO::Wrapper execQueryUserAgreement();
	// Query privacy policy
	AgreementJsonVO::Wrapper execQueryPrivacyAgreement();
	// Submit feedback
	StringJsonVO::Wrapper execAddFeedback(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload);
	// Submit contact customer message
	StringJsonVO::Wrapper execAddCustomerService(const ContactCustomerSubmitDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_MY_CONTROLLER_
