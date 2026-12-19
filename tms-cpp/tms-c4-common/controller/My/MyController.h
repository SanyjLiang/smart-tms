#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/03 14:58:34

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

#ifndef _MY_CONTROLLER_H_
#define _MY_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/My/FeedbackDTO.h"
#include "domain/vo/My/FeedbackVO.h"
#include "domain/vo/My/PrivacypolicyVO.h"
#include "domain/vo/My/UseragreementVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("my.tags")

class MyController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(MyController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.feedback.add.summary"), addFeedback, StringJsonVO::Wrapper, API_TAG,
        info->body.name = "dto";
        info->body.type = FeedbackAddDTO::Wrapper::Class::getType();
        info->body.required = true;
        info->bodyContentType = "application/json";
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_403, "application/json"););
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-feedback", addFeedback,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execAddFeedback(parseFeedback(request), authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.privacy.query.summary"), queryPrivacy, PrivacypolicyJsonVO::Wrapper, API_TAG,
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_404, "application/json"););
    API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/common/mine/query-privacy-policy", queryPrivacy, execQueryPrivacy());

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("my.user_agreement.query.summary"), queryUserAgreement, UseragreementJsonVO::Wrapper, API_TAG,
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_404, "application/json"););
    API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/common/mine/query-user-agreement", queryUserAgreement, execQueryUserAgreement());

private:

    FeedbackAddDTO::Wrapper parseFeedback(const std::shared_ptr<IncomingRequest>& request) const;
    StringJsonVO::Wrapper execAddFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& payload);

    PrivacypolicyJsonVO::Wrapper execQueryPrivacy();

    UseragreementJsonVO::Wrapper execQueryUserAgreement();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_MY_CONTROLLER_H_
