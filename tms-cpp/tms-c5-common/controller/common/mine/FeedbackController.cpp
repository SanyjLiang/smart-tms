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
#include "FeedbackController.h"
#include "service/common/mine/FeedbackService.h"


StringJsonVO::Wrapper FeedbackController::execAddFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto response = StringJsonVO::createShared();
    if (!dto) { response->init(nullptr, RS_PARAMS_INVALID); response->message = "request body is required"; return response; }
    const auto error = dto->validate();
    if (!error.empty()) { response->init(nullptr, RS_PARAMS_INVALID); response->message = error; return response; }
    const auto id = FeedbackService().addFeedback(dto, payload);
    if (id.empty()) {
        response->fail(nullptr);
        return response;
    }
    // The response is the feedback id as a plain string, it follows the c8 contract
    response->success(id);
    return response;
}

StringJsonVO::Wrapper FeedbackController::responseExample()
{
    auto response = StringJsonVO::createShared();
    response->success(std::string("10001"));
    return response;
}
