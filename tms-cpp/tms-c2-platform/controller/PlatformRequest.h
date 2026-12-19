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
#pragma once
#include "domain/dto/PayloadDTO.h"
#include "service/ServiceException.h"
#include "oatpp/web/protocol/http/Http.hpp"
#include <charconv>
#include <string>

namespace platformrequest {

inline bool parseNumber(const std::string& text, int64_t& value)
{
    if (text.empty() || text.front() < '0' || text.front() > '9') return false;
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

inline bool isEmployee(const PayloadDTO& actor)
{
    return actor.getUserType() == 1 && actor.getEnterpriseId() > 0;
}

inline oatpp::web::protocol::http::Status errorStatus(ServiceErrorCode code)
{
    using oatpp::web::protocol::http::Status;
    switch (code) {
    case ServiceErrorCode::InvalidArgument: return Status::CODE_400;
    case ServiceErrorCode::Forbidden: return Status::CODE_403;
    case ServiceErrorCode::NotFound: return Status::CODE_404;
    case ServiceErrorCode::Conflict: return Status::CODE_409;
    }
    return Status::CODE_500;
}

} // namespace platformrequest
