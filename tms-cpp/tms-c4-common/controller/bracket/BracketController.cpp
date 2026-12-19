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
#include "stdafx.h"
#include "BracketController.h"
#include "URIUtil.h"
#include "service/bracket/BracketService.h"
#include "Message.h"
#include <exception>
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_set>

namespace
{
    template<class Integer>
    bool parseInteger(std::string_view text, Integer& value)
    {
        if (text.empty()) {
            return false;
        }

        const auto end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, value);
        return result.ec == std::errc{} && result.ptr == end;
    }

    inline bool decodeParameter(std::string& text)
    {
        constexpr std::string_view hex = "0123456789abcdefABCDEF";
        for (auto index = text.find('%'); index != std::string::npos; index = text.find('%', index + 3)) {
            if (text.size() - index < 3 ||
                hex.find(text[index + 1]) == std::string_view::npos ||
                hex.find(text[index + 2]) == std::string_view::npos) {
                return false;
            }
        }
        std::replace(text.begin(), text.end(), '+', ' ');
        text = URIUtil::urlDecode(text);
        return text.find('\0') == std::string::npos;
    }

    BracketQuery::Wrapper readQuery(const oatpp::web::protocol::http::QueryParams& params)
    {
        auto query = BracketQuery::createShared();
        const auto& properties = BracketQuery::Wrapper::getPropertiesMap();
        std::unordered_set<std::string> seen;
        for (const auto& param : params.getAll()) {
            const auto name = param.first.toString().getValue({});
            const auto field = properties.find(name);
            if (field == properties.end()) {
                continue;
            }

            auto value = param.second.toString().getValue({});
            if (!seen.insert(name).second || !decodeParameter(value)) {
                return nullptr;
            }

            if (field->second->type == oatpp::UInt64::Class::getType()) {
                std::uint64_t number = 0;
                if (!parseInteger(value, number)) {
                    return nullptr;
                }
                query[name] = oatpp::UInt64(number);
            } else if (field->second->type == oatpp::Int32::Class::getType()) {
                std::int32_t number = 0;
                if (!parseInteger(value, number)) {
                    return nullptr;
                }
                query[name] = oatpp::Int32(number);
            } else if (field->second->type == oatpp::String::Class::getType()) {
                if (value.empty()) {
                    continue;
                }

                query[name] = oatpp::String(value);
            }
        }

        return query;
    }
}

BracketPageJsonVO::Wrapper BracketController::execQueryAll(const QueryParams& params, const PayloadDTO& caller)
{
    auto response = BracketPageJsonVO::createShared();
    std::int64_t userId = 0;
    if (!parseInteger(caller.getId(), userId) || userId <= 0) {
        response->init(nullptr, RS_UNAUTHORIZED);
        return response;
    }

    const auto query = readQuery(params);
    if (!query || !query->validate()) {
        response->init(nullptr, RS_PARAMS_INVALID);
        return response;
    }

    try {
        response->success(BracketService().listAll(query, userId));
    } catch (const std::exception& error) {
        OATPP_LOGE("BracketController", "%s", error.what());
        response->init(nullptr, RS_SERVER_ERROR);
    }
    return response;
}
