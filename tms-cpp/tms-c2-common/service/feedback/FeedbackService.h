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
#ifndef _FEEDBACK_SERVICE_H_
#define _FEEDBACK_SERVICE_H_

#include "domain/dto/feedback/FeedbackPageDTO.h"
#include "domain/dto/feedback_dto.hpp"
#include "domain/query/feedback_query.hpp"
#include "domain/vo/feedback_vo.hpp"
#include "domain/dto/PayloadDTO.h"

class FeedbackService
{
public:
    std::string submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload);
    // Submit one plain message of the current user without attachment
    std::string submitMessage(const std::string& content, const PayloadDTO& payload);

private:
    std::string insertFeedback(const std::string& content, const std::string& attachment,
        const PayloadDTO& payload);
};

#endif // !_FEEDBACK_SERVICE_H_
