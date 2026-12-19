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
#include <charconv>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include "oatpp/core/Types.hpp"

namespace hermir
{
inline oatpp::String decodeQueryValue(const oatpp::String& value)
{
	if (!value) return nullptr;
	const std::string encoded = value;
	std::string decoded;
	decoded.reserve(encoded.size());
	for (std::size_t i = 0; i < encoded.size(); ++i)
	{
		if (encoded[i] == '%')
		{
			if (encoded.size() - i < 3) throw std::invalid_argument("Incomplete URL escape");
			unsigned int byte = 0;
			const auto parsed = std::from_chars(encoded.data() + i + 1, encoded.data() + i + 3, byte, 16);
			if (parsed.ec != std::errc() || parsed.ptr != encoded.data() + i + 3)
				throw std::invalid_argument("Invalid URL escape");
			decoded += static_cast<char>(byte);
			i += 2;
		}
		else decoded += encoded[i] == '+' ? ' ' : encoded[i];
	}
	return oatpp::String(decoded);
}

inline std::uint64_t parsePositiveNumber(const oatpp::String& value, std::uint64_t defaultValue)
{
	if (!value) return defaultValue;
	const std::string text = decodeQueryValue(value);
	std::uint64_t number = 0;
	const auto parsed = std::from_chars(text.data(), text.data() + text.size(), number);
	if (parsed.ec != std::errc() || parsed.ptr != text.data() + text.size() ||
		number == 0 || number > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
		throw std::invalid_argument("Invalid positive integer");
	return number;
}
}
