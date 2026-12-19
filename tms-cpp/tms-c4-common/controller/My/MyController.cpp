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
#include "stdafx.h"
#include "MyController.h"
#include "service/My/MyService.h"

FeedbackAddDTO::Wrapper MyController::parseFeedback(const std::shared_ptr<IncomingRequest>& request) const
{
    const auto body = request->readBodyToString();
    oatpp::parser::Caret caret(body);
    const auto dto = getDefaultObjectMapper()->readFromCaret<FeedbackAddDTO::Wrapper>(caret);
    caret.skipBlankChars();
    if (!dto || caret.hasError() || caret.getPosition() != caret.getDataSize()) {
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_400, ZH_WORDS_GETTER("my.feedback.validation.invalidBody"));
    }
    return dto;
}

StringJsonVO::Wrapper MyController::execAddFeedback(
    const FeedbackAddDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    const std::string error = dto->validate();
    if (!error.empty()) {
        auto result = StringJsonVO::createShared();
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    auto result = StringJsonVO::createShared();
    result->success(MyService().saveFeedback(dto, payload));
    return result;
}

PrivacypolicyJsonVO::Wrapper MyController::execQueryPrivacy()
{
    auto result = PrivacypolicyJsonVO::createShared();
    result->success(MyService().getPrivacy());
    return result;
}

UseragreementJsonVO::Wrapper MyController::execQueryUserAgreement()
{
    auto result = UseragreementJsonVO::createShared();
    result->success(MyService().getUserAgreement());
    return result;
}
