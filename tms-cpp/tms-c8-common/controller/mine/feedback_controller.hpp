#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _FEEDBACK_CONTROLLER_HPP_
#define _FEEDBACK_CONTROLLER_HPP_

#include "ApiHelper.h"
#include "CustomerAuthorizeHandler.h"
#include "ServerInfo.h"
#include "../../domain/dto/feedback_dto.hpp"
#include "../../domain/dto/contact_customer_dto.hpp"
#include "domain/vo/BaseJsonVO.h"
#include "../../domain/vo/feedback/FeedbackJsonVO.h"


#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("mine.tag")

class FeedbackController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FeedbackController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("mine.add-feedback.summary"),
        submitFeedback,
        StringJsonVO::Wrapper,
        API_TAG,
        info->addConsumes<FeedbackSubmitDTO::Wrapper>("application/json");
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST,
        "/app/common/mine/add-feedback",
        submitFeedback,
        BODY_DTO(FeedbackSubmitDTO::Wrapper, dto),
        execSubmitFeedback(dto, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("mine.add-customer-service.summary"),
        submitContactCustomer,
        StringJsonVO::Wrapper,
        API_TAG,
        info->addConsumes<ContactCustomerSubmitDTO::Wrapper>("application/json");
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST,
        "/app/common/mine/add-customer-service",
        submitContactCustomer,
        BODY_DTO(ContactCustomerSubmitDTO::Wrapper, dto),
        execSubmitContactCustomer(dto, authObject->getPayload()));

private:
    StringJsonVO::Wrapper execSubmitFeedback(
        const FeedbackSubmitDTO::Wrapper& dto,
        const PayloadDTO& payload);
    StringJsonVO::Wrapper execSubmitContactCustomer(
        const ContactCustomerSubmitDTO::Wrapper& dto,
        const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FEEDBACK_CONTROLLER_HPP_
