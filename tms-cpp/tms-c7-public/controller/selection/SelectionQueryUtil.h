#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 23:16:00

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
#ifndef _SELECTION_QUERY_UTIL_
#define _SELECTION_QUERY_UTIL_

#include <cctype>
#include <cstdint>
#include <limits>
#include <string>

namespace selection_query_util {

inline int hexDigitValue(char ch)
{
	if (ch >= '0' && ch <= '9') {
		return ch - '0';
	}
	if (ch >= 'a' && ch <= 'f') {
		return ch - 'a' + 10;
	}
	if (ch >= 'A' && ch <= 'F') {
		return ch - 'A' + 10;
	}
	return -1;
}

inline std::string trimAscii(const std::string& text)
{
	std::size_t begin = 0;
	while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) {
		++begin;
	}
	std::size_t end = text.size();
	while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
		--end;
	}
	return text.substr(begin, end - begin);
}

// Safely decodes application/x-www-form-urlencoded query values without throwing.
inline bool tryDecodeQueryText(const std::string& raw, std::string& out)
{
	out.clear();
	out.reserve(raw.size());
	for (std::size_t i = 0; i < raw.size(); ++i) {
		const char ch = raw[i];
		if (ch == '+') {
			out.push_back(' ');
		}
		else if (ch == '%') {
			if (i + 2 >= raw.size()) {
				return false;
			}
			const int hi = hexDigitValue(raw[i + 1]);
			const int lo = hexDigitValue(raw[i + 2]);
			if (hi < 0 || lo < 0) {
				return false;
			}
			out.push_back(static_cast<char>((hi << 4) | lo));
			i += 2;
		}
		else {
			out.push_back(ch);
		}
	}
	return true;
}

inline bool tryParseUInt32(const std::string& raw, std::uint32_t& out)
{
	if (raw.empty()) {
		return false;
	}
	std::uint64_t value = 0;
	constexpr std::uint64_t maxVal = static_cast<std::uint64_t>((std::numeric_limits<std::uint32_t>::max)());
	for (char ch : raw) {
		if (!std::isdigit(static_cast<unsigned char>(ch))) {
			return false;
		}
		value = value * 10 + static_cast<std::uint64_t>(ch - '0');
		if (value > maxVal) {
			return false;
		}
	}
	out = static_cast<std::uint32_t>(value);
	return true;
}

inline bool tryParsePositiveUInt64(const std::string& raw, std::uint64_t& out)
{
	if (raw.empty()) {
		return false;
	}
	std::uint64_t value = 0;
	constexpr std::uint64_t maxVal = (std::numeric_limits<std::uint64_t>::max)();
	for (char ch : raw) {
		if (!std::isdigit(static_cast<unsigned char>(ch))) {
			return false;
		}
		const std::uint64_t digit = static_cast<std::uint64_t>(ch - '0');
		if (value > (maxVal - digit) / 10) {
			return false;
		}
		value = value * 10 + digit;
	}
	if (value == 0) {
		return false;
	}
	out = value;
	return true;
}

} // namespace selection_query_util

#endif // !_SELECTION_QUERY_UTIL_
