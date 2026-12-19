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

#include "CustomerAuthorizeHandler.h"
#include <charconv>
#include <cstdint>

// Keep C2 claim validation local to this service, after the shared RSA check.
class C2AuthorizeHandler final : public CustomerAuthorizeHandler
{
public:
    std::shared_ptr<AuthorizationObject> authorize(const oatpp::String& token) override
    {
        const auto verified = CustomerAuthorizeHandler::authorize(token);
        auto payload = std::static_pointer_cast<CustomerAuthorizeObject>(verified)->getPayload();
        const auto claims = jwt::decode(payload.getToken()).get_payload_json();
        const auto positiveClaim = [&claims](const char* key) -> int64_t {
            const auto it = claims.find(key);
            if (it == claims.end()) return 0;
            const auto& value = it->second;
            int64_t number = 0;
            if (value.is<int64_t>()) {
                number = value.get<int64_t>();
            } else if (value.is<std::string>()) {
                const auto& text = value.get<std::string>();
                const auto end = text.data() + text.size();
                const auto parsed = std::from_chars(text.data(), end, number);
                if (parsed.ec != std::errc{} || parsed.ptr != end) return 0;
            }
            return number > 0 ? number : 0;
        };
        payload.setEnterpriseId(positiveClaim("enterpriseId"));
        const auto type = positiveClaim("userType");
        payload.setUserType(type <= INT32_MAX ? static_cast<int32_t>(type) : 0);
        return std::make_shared<CustomerAuthorizeObject>(payload);
    }
};
