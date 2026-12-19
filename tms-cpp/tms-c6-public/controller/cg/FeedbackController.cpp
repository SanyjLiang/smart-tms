#include "stdafx.h"
#include <stdexcept>
#include <string>
#include "FeedbackController.h"

StringJsonVO::Wrapper FeedbackController::execSubmitFeedback(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto result = StringJsonVO::createShared();
    if (!dto)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = "request body is required";
        return result;
    }
    const auto error = dto->validate();
    if (error)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    try
    {
        result->success(FeedbackService().submit(dto, payload));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        OATPP_LOGE("FeedbackController", "submit failed: %s", e.what());
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}
