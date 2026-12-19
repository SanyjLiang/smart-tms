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
#include "stdafx.h"
#include "PrivacyPolicyController.h"
#include "service/profile/ProfileService.h"

PrivacyPolicyJsonVO::Wrapper PrivacyPolicyController::execQueryPrivacyPolicy()
{
    auto response = PrivacyPolicyJsonVO::createShared();
    try
    {
        const auto dto = ProfileService().queryPrivacyPolicy();
        if (dto)
            response->success(dto);
        else
            response->fail(nullptr);
    }
    catch (const std::exception&)
    {
        response->init(nullptr, RS_SERVER_ERROR);
    }
    return response;
}
