#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
 @Date: 2026/11/26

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
#ifndef _DATA_SELECTION_VALIDATION_H_
#define _DATA_SELECTION_VALIDATION_H_
#include <charconv>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>

namespace DataSelectionValidation {
inline uint64_t number(const std::string& text, uint64_t maximum, bool allowZero = false)
{
    uint64_t value = 0;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), value);
    if (text.empty() || text.front() < '0' || text.front() > '9' ||
        parsed.ec != std::errc() || parsed.ptr != text.data() + text.size() ||
        value > maximum || (!allowZero && value == 0)) {
        throw std::invalid_argument("Invalid numeric query parameter");
    }
    return value;
}

inline std::string trim(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}
}
#endif
