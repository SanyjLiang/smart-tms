#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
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

#include <charconv>
#include <stdexcept>
#include <string_view>
#include "oatpp/parser/json/mapping/Deserializer.hpp"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

class StrictJsonRequest
{
    using Deserializer = oatpp::parser::json::mapping::Deserializer;

    template<class Integer>
    static oatpp::Void readInteger(Deserializer*, oatpp::parser::Caret& caret,
        const Deserializer::Type* type)
    {
        if (caret.isAtText("null", true)) {
            return oatpp::Void(type);
        }

        const char* begin = caret.getCurrData();
        const char* end = caret.getData() + caret.getDataSize();
        typename Integer::UnderlyingType value{};
        const auto parsed = std::from_chars(begin, end, value);
        if (parsed.ec != std::errc{}) {
            caret.setError("Expected an in-range JSON integer", 1);
            return oatpp::Void(type);
        }

        const char* firstDigit = *begin == '-' ? begin + 1 : begin;
        if ((*firstDigit == '0' && parsed.ptr - firstDigit > 1) ||
            (parsed.ptr != end && std::string_view(" \t\r\n,]}").find(*parsed.ptr) == std::string_view::npos)) {
            caret.setError("Invalid JSON integer", 1);
            return oatpp::Void(type);
        }
        caret.setPosition(caret.getPosition() + (parsed.ptr - begin));
        return Integer(value);
    }

public:
    template<class Wrapper>
    static Wrapper read(const oatpp::web::protocol::http::incoming::Request& request)
    {
        static const auto deserializer = [] {
            auto parser = std::make_shared<Deserializer>();
            parser->setDeserializerMethod(oatpp::Int32::Class::getType()->classId, readInteger<oatpp::Int32>);
            parser->setDeserializerMethod(oatpp::Int64::Class::getType()->classId, readInteger<oatpp::Int64>);
            return parser;
        }();

        try {
            const auto body = request.readBodyToString();
            if (!body || body->empty()) {
                return {};
            }
            oatpp::parser::Caret caret(body);
            auto result = deserializer->deserialize(caret, Wrapper::Class::getType()).template cast<Wrapper>();
            caret.skipBlankChars();
            return caret.hasError() || caret.canContinue() ? Wrapper{} : result;
        } catch (const std::runtime_error&) {
            return {};
        }
    }
};
