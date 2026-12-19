#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/22 16:30:00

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
#ifndef _AGREEMENT_CONTROLLER_
#define _AGREEMENT_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/youlong/GetAgreementVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("mine.tag")

/**
 * Agreement interfaces (user agreement / privacy policy)
 */
class AgreementController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(AgreementController);
public:
	// 1. Get user agreement
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("mine.query-user-agreement.summary"),
		getUserAgreement, GetAgreementJsonVO::Wrapper, API_TAG
	);
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(
		API_M_GET, "/app/common/mine/query-user-agreement", getUserAgreement,
		execGetAgreement("user_agreement"));

	// 2. Get privacy policy
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("mine.query-privacy-policy.summary"),
		getPrivacyPolicy, GetAgreementJsonVO::Wrapper, API_TAG
	);
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(
		API_M_GET, "/app/common/mine/query-privacy-policy", getPrivacyPolicy,
		execGetAgreement("privacy"));

private:
	// Query one agreement by its config type
	GetAgreementJsonVO::Wrapper execGetAgreement(const std::string& type);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_AGREEMENT_CONTROLLER_
