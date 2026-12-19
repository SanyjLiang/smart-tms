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
#ifndef TMS_C5_COMMON_MINE_PRIVACY_AGREEMENT_CONTROLLER_H
#define TMS_C5_COMMON_MINE_PRIVACY_AGREEMENT_CONTROLLER_H
#include "domain/query/common/mine/AgreementQuery.h"
#include "domain/vo/common/mine/AgreementVO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("mine.tags.t1")
class PrivacyAgreementController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(PrivacyAgreementController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("mine.privacy-agreement.summary"),
        queryPrivacyAgreement, AgreementJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("mine.privacy-agreement.description");
        API_DEF_QUERY_PARAM_BUILD(AgreementQuery);
        info->responses.at(Status::CODE_200).addExample("success", responseExample());
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/mine/query-privacy-policy",
        queryPrivacyAgreement, AgreementQuery, execQueryPrivacyAgreement(query));
private:
    AgreementJsonVO::Wrapper execQueryPrivacyAgreement(const AgreementQuery::Wrapper& query);
    static AgreementJsonVO::Wrapper responseExample();
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !TMS_C5_COMMON_MINE_PRIVACY_AGREEMENT_CONTROLLER_H
