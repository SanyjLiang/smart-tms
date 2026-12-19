#pragma once

#ifndef TMS_C6_FEEDBACK_CONTROLLER_H
#define TMS_C6_FEEDBACK_CONTROLLER_H

#include "domain/dto/cg/FeedbackDTO.h"
#include "service/cg/feedback/FeedbackService.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("mine.tag")

class FeedbackController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FeedbackController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("mine.add-feedback.summary"), submitFeedback, StringJsonVO::Wrapper, API_TAG,
        info->addConsumes<FeedbackSubmitDTO::Wrapper>("application/json");
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST, "/app/common/mine/add-feedback", submitFeedback,
        BODY_DTO(FeedbackSubmitDTO::Wrapper, dto), execSubmitFeedback(dto, authObject->getPayload())
    );

private:
    StringJsonVO::Wrapper execSubmitFeedback(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif
