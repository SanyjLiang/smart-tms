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
#include "AgreementService.h"
#include "dao/common/mine/SystemConfigDAO.h"

namespace
{
    // key is the t_system_config row key, type is returned to the client as is
    AgreementDTO::Wrapper queryAgreement(const std::string& key, const std::string& type)
    {
        auto config = SystemConfigDAO().queryByKey(key);
        if (!config) return nullptr;
        auto dto = AgreementDTO::createShared();
        dto->type = type;
        dto->content = config->getConfigValue();
        return dto;
    }
}

AgreementDTO::Wrapper AgreementService::queryUserAgreement(const AgreementQuery::Wrapper&)
{
    return queryAgreement("user_agreement", "user_agreement");
}

AgreementDTO::Wrapper AgreementService::queryPrivacyAgreement(const AgreementQuery::Wrapper&)
{
    // The config key is privacy_agreement in t_system_config, it is also the type
    // returned to the client, exactly like the c8 implementation
    return queryAgreement("privacy_agreement", "privacy_agreement");
}