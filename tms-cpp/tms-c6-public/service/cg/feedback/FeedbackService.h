/* Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy at http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License. */
#pragma once
#include "domain/dto/cg/FeedbackDTO.h"
#include "domain/dto/PayloadDTO.h"
#include <string>

class FeedbackService
{
public:
    /**
     * Store one feedback with its image urls.
     *
     * @return id of the new feedback row
     * @throws std::invalid_argument when the payload is not usable
     * @throws std::runtime_error when the employee or the insert is missing
     */
    std::string submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload);

    // Store a plain text message (contact customer service) as a feedback row.
    std::string submitMessage(const std::string& content, const PayloadDTO& payload);

private:
    std::string insertFeedback(const std::string& content, const std::string& imageUrls,
                               const PayloadDTO& payload);
    static std::string serializeImageUrls(const oatpp::List<oatpp::String>& imageUrlList);
    static std::string escapeJsonString(const std::string& text);
};
