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
#ifndef PROFILE_USER_AGREEMENTDTO_H
#define PROFILE_USER_AGREEMENTDTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class UserAgreementDTO : public oatpp::DTO
{
    DTO_INIT(UserAgreementDTO, DTO);

    // 协议类型
    DTO_FIELD(oatpp::String, type);
    DTO_FIELD_INFO(type) {
        info->description = ZH_WORDS_GETTER("profile.field.agreement-type");
    }

    // User agreement content.
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = ZH_WORDS_GETTER("profile.field.agreement-content");
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // PROFILE_USER_AGREEMENTDTO_H
