/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "MyService.h"
#include "dao/My/MyDAO.h"
#include "id/SnowFlake.h"
#include <charconv>
#include "oatpp/parser/json/mapping/ObjectMapper.hpp"

using Status = oatpp::web::protocol::http::Status;

namespace {
PtrSystemConfigDO getAgreement(const std::string& key) {
    auto config = MyDAO::open().selectAgreement(key);
    OATPP_ASSERT_HTTP(config, Status::CODE_404, "Agreement configuration not found");
    return config;
}
}

PrivacypolicyDTO::Wrapper MyService::getPrivacy() {
    auto config = getAgreement(SystemConfigDO::PRIVACY_AGREEMENT_KEY);
    auto data = PrivacypolicyDTO::createShared();
    data->type = "privacy";
    data->content = config->getConfigValue();
    return data;
}

UseragreementDTO::Wrapper MyService::getUserAgreement() {
    auto config = getAgreement(SystemConfigDO::USER_AGREEMENT_KEY);
    auto data = UseragreementDTO::createShared();
    data->type = "user_agreement";
    data->content = config->getConfigValue();
    return data;
}

oatpp::String MyService::saveFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& payload) {
    const auto id = payload.getId();
    std::int64_t userId = 0;
    const auto end = id.data() + id.size();
    const auto parsed = std::from_chars(id.data(), end, userId);
    OATPP_ASSERT_HTTP(parsed.ec == std::errc{} && parsed.ptr == end && userId > 0 && !payload.getUsername().empty(),
                      Status::CODE_403, "Feedback author identity required");

    auto dao = MyDAO::open();
    auto feedback = dao.selectFeedbackAuthor(userId, payload.getUsername());
    OATPP_ASSERT_HTTP(feedback, Status::CODE_403, "Feedback author is unavailable or ambiguous");
    feedback->setCreateUserTypeDesc(ZH_WORDS_GETTER(feedback->getCreateUserType() == 2
        ? "my.feedback.driver" : "my.feedback.employee"));
    feedback->setFeedbackId(SnowFlake::getInstance()->nextId());
    feedback->setFeedbackContent(*dto->content);
    if (dto->imageUrlList && !dto->imageUrlList->empty()) {
        auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
        const auto attachment = mapper->writeToString(dto->imageUrlList);
        OATPP_ASSERT_HTTP(attachment->size() <= 500, Status::CODE_400, "Attachment list too long");
        feedback->setFeedbackAttachment(*attachment);
    }
    OATPP_ASSERT_HTTP(dao.insert(*feedback) == 1, Status::CODE_500, "Could not save feedback");

    return std::to_string(feedback->getFeedbackId());
}
