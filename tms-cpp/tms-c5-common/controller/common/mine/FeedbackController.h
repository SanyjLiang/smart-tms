#pragma once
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
#ifndef TMS_C5_COMMON_MINE_FEEDBACK_CONTROLLER_H
#define TMS_C5_COMMON_MINE_FEEDBACK_CONTROLLER_H
#include "domain/dto/common/mine/FeedbackAddDTO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("mine.tags.t1")
class FeedbackController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FeedbackController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("mine.feedback.summary"),
        addFeedback, StringJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("mine.feedback.description");
        auto requestExample = FeedbackAddDTO::createShared();
        requestExample->content = ZH_WORDS_GETTER("mine.feedback.content-example");
        info->body.addExample("default", requestExample);
        auto requestWithImage = FeedbackAddDTO::createShared();
        requestWithImage->content = requestExample->content;
        requestWithImage->imageUrlList->push_back("feedback/example.png");
        info->body.addExample("with-image", requestWithImage);
        info->responses.at(Status::CODE_200).addExample("success", responseExample());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/mine/add-feedback", addFeedback,
        BODY_DTO(FeedbackAddDTO::Wrapper, dto), execAddFeedback(dto, authObject->getPayload()));
private:
    StringJsonVO::Wrapper execAddFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& payload);
    static StringJsonVO::Wrapper responseExample();
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !TMS_C5_COMMON_MINE_FEEDBACK_CONTROLLER_H
