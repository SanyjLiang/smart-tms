#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/20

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
#ifndef PROFILE_PRIVACYPOLICY_CONTROLLER_H
#define PROFILE_PRIVACYPOLICY_CONTROLLER_H

#include "domain/vo/profile/PrivacyPolicyVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("profile.tags.t1")

class PrivacyPolicyController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(PrivacyPolicyController);
public:
    // Declare the endpoint contract and authentication requirement.
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("profile.privacy-policy.summary"),
        queryPrivacyPolicy, PrivacyPolicyJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("profile.framework-note");
    );

    // Bind the request to its business implementation placeholder.
    API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/common/mine/query-privacy-policy",
        queryPrivacyPolicy, execQueryPrivacyPolicy());

private:
    PrivacyPolicyJsonVO::Wrapper execQueryPrivacyPolicy();
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // PROFILE_PRIVACYPOLICY_CONTROLLER_H
