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
#include "domain/GlobalInclude.h"
#include "domain/vo/NoDataJsonVO.h"
#include "URIUtil.h"
#include <cctype>

namespace queryParameter {
// Read a single optional value and decode its percent escapes exactly once.
inline std::string read(const oatpp::web::protocol::http::QueryParams& params, const char* name, oatpp::String& value) {
    value = nullptr;
    for (const auto& param : params.getAll()) {
        if (param.first.toString() != name) continue;
        if (value) return ZH_WORDS_GETTER("queryParameter.duplicate") + name;
        const auto raw = param.second.toString();
        for (auto pos = raw->find('%'); pos != std::string::npos; pos = raw->find('%', pos + 3)) {
            if (raw->size() - pos < 3 || !std::isxdigit(static_cast<unsigned char>((*raw)[pos + 1]))
                || !std::isxdigit(static_cast<unsigned char>((*raw)[pos + 2]))) {
                return ZH_WORDS_GETTER("queryParameter.invalidEncoding") + name;
            }
        }
        value = URIUtil::urlDecode(*raw);
    }
    return {};
}

inline NoDataJsonVO::Wrapper invalidResult(const std::string& message) {
    auto result = NoDataJsonVO::createShared();
    result->init(RS_PARAMS_INVALID);
    result->message = message;
    return result;
}
}
