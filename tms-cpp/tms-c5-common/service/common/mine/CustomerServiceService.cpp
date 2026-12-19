/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#include "CustomerServiceService.h"
#include "service/common/mine/FeedbackService.h"

std::string CustomerServiceService::submit(const CustomerServiceQuestionDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto feedback = FeedbackAddDTO::createShared();
    feedback->content = dto->content;
    const std::string id = FeedbackService().addFeedback(feedback, payload);
    if (id.empty())
        throw std::runtime_error("feedback insert failed");
    return id;
}
