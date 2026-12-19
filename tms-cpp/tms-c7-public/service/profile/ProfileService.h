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
#include "domain/dto/profile/UserAgreementDTO.h"
#include "domain/dto/profile/PrivacyPolicyDTO.h"
#include "domain/dto/profile/CustomerServiceDTO.h"
#include "domain/dto/profile/FeedbackAddDTO.h"

#include <string>

class PayloadDTO;

class ProfileService
{
public:
    UserAgreementDTO::Wrapper queryUserAgreement();
    PrivacyPolicyDTO::Wrapper queryPrivacyPolicy();
    std::string addFeedback(const FeedbackAddDTO::Wrapper& dto, const PayloadDTO& creator);
    std::string addCustomerService(const CustomerServiceDTO::Wrapper& dto, const PayloadDTO& creator);

private:
    std::string insertFeedback(const std::string& content, const std::string& attachment,
        const PayloadDTO& creator);
};
