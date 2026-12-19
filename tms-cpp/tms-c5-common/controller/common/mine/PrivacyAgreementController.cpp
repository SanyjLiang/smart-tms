/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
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
#include "stdafx.h"
#include "PrivacyAgreementController.h"
#include "service/common/mine/AgreementService.h"

AgreementJsonVO::Wrapper PrivacyAgreementController::execQueryPrivacyAgreement(const AgreementQuery::Wrapper& query)
{
	if (!query)
	{
		auto response = AgreementJsonVO::createShared();
		response->init(nullptr, RS_PARAMS_INVALID);
		response->message = "query is required.";
		return response;
	}
	const std::string error = query->validate();
	if (!error.empty())
	{
		auto response = AgreementJsonVO::createShared();
		response->init(nullptr, RS_PARAMS_INVALID);
		response->message = error;
		return response;
	}
	auto data = AgreementService().queryPrivacyAgreement(query); if (!data) { auto failed = AgreementJsonVO::createShared(); failed->fail(nullptr); return failed; } auto result = AgreementJsonVO::createShared(); result->success(data); return result;
}

AgreementJsonVO::Wrapper PrivacyAgreementController::responseExample()
{
	auto data = AgreementDTO::createShared();
	data->type = "privacy_agreement";
	data->content = ZH_WORDS_GETTER("mine.privacy-agreement.content-example");
	auto response = AgreementJsonVO::createShared();
	response->success(data);
	return response;
}
