#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
 @Date: 2026/11/29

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
#ifndef _SERVICE_SUPPORT_H_
#define _SERVICE_SUPPORT_H_

#include <cstdint>
#include <string>
#include "domain/dto/PayloadDTO.h"
#include "oatpp/core/Types.hpp"

namespace service_support
{
    // Resolved login identity used by service-layer business rules.
    struct ActorContext
    {
        int64_t actorId = 0;
        int64_t enterpriseId = 0;
        int32_t userType = 0; // 1 platform user, 2 driver
        std::string actualName;
        std::string userTypeDescription;
    };

    bool parsePositiveId(const std::string& value, int64_t& id);
    bool resolveActor(const PayloadDTO& payload, ActorContext& context);
    bool resolveEmployee(const PayloadDTO& payload, ActorContext& context);
    bool resolveDriver(const PayloadDTO& payload, ActorContext& context);

    inline bool isEmployee(const ActorContext& context) { return context.userType == 1; }
    inline bool isDriver(const ActorContext& context) { return context.userType == 2; }

    std::string now();
    std::string datePart(const std::string& dateTime);
    std::string formatDecimal(double value, int precision = 4);
    std::string maskMiddle(const std::string& value, size_t prefix, size_t suffix);
    inline std::string maskPhone(const std::string& value) { return maskMiddle(value, 3, 4); }
    inline std::string maskBankAccount(const std::string& value) { return maskMiddle(value, 6, 4); }
    std::string joinFileKeys(const oatpp::List<oatpp::String>& values);
}

#endif // !_SERVICE_SUPPORT_H_