#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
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
#ifndef _WAYBILLLOADUNLOADVALIDATION_
#define _WAYBILLLOADUNLOADVALIDATION_
#include "../../GlobalInclude.h"
#include "oatpp/core/Types.hpp"
#include <cmath>
#include <cstddef>
#include <string>
#include <cstdint>
#include <limits>

namespace waybillValidation {
    inline bool isSupportedWaybillId(const oatpp::UInt64& id)
    {
        constexpr auto maxId = static_cast<std::uint64_t>(
            (std::numeric_limits<std::int64_t>::max)());

        return id && *id > 0 && *id <= maxId;
    }

	// 检查文字是否存在。纯空格也算未填写,跳过检查文字开头的制表符，回车和换行
	inline bool hasText(const oatpp::String& value) {
		return value && value->find_first_not_of(" \t\r\n") != std::string::npos;
	}

    // 检查图片列表，images为图片的标识字符串。图片列表可以为空。传了图片时，每一项都要有值
    inline bool hasValidImageItems(const oatpp::List<oatpp::String>& images)
    {
        if (!images) {
            return true;
        }

        for (const auto& image : *images) {
            if (!hasText(image)) {
                return false;
            }
        }

        return true;
    }

    // 检查时间，上传时间格式是 YYYY-MM-DD HH:mm:ss，同时检查日期是否实际存在
    inline bool isValidCreateTime(const oatpp::String& value)
    {
        if (!value || value->size() != 19) {
            return false;
        }

        const auto& text = *value;
        if (text[4] != '-' || text[7] != '-' || text[10] != ' ' ||
            text[13] != ':' || text[16] != ':') {
            return false;
        }

        // 检查其余位置，必须是数字
        for (std::size_t i = 0; i < text.size(); ++i) {
            if (i == 4 || i == 7 || i == 10 || i == 13 || i == 16) {
                continue;
            }
            if (text[i] < '0' || text[i] > '9') {
                return false;
            }
        }

        // 从指定位置读取两位数字
        const auto readTwoDigits = [&text](std::size_t pos) {
            return (text[pos] - '0') * 10 + (text[pos + 1] - '0');
        };

        const int year = readTwoDigits(0) * 100 + readTwoDigits(2);
        const int month = readTwoDigits(5);
        const int day = readTwoDigits(8);
        if (year < 1000 || month < 1 || month > 12 || day < 1) {
            return false;
        }

        constexpr int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        const bool isLeapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
        const int maxDay = daysInMonth[month - 1] + (month == 2 && isLeapYear ? 1 : 0);

        return day <= maxDay && readTwoDigits(11) < 24 &&
            readTwoDigits(14) < 60 && readTwoDigits(17) < 60;
    }

    // 新增和修改DTO共用这个方法，检测凭证，图片，上传时间，磅重，经纬度
    template <typename DTO>
    std::string validateLoadUnloadFields(const DTO& dto)
    {
        if (!dto.attachment || dto.attachment->empty()) {
            return ZH_WORDS_GETTER("waybill.validation.attachment-required");
        }

        if (!hasValidImageItems(dto.attachment) ||
            !hasValidImageItems(dto.sceneAttachment) ||
            !hasValidImageItems(dto.poundListAttachment)) {
            return ZH_WORDS_GETTER("waybill.validation.image-item-empty");
        }

        if (!isValidCreateTime(dto.createTime)) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-create-time");
        }

        if (dto.weight && (!std::isfinite(*dto.weight) || *dto.weight < 0)) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-weight");
        }

        if (dto.latitude && (!std::isfinite(*dto.latitude) ||
            *dto.latitude < -90 || *dto.latitude > 90)) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-latitude");
        }

        if (dto.longitude && (!std::isfinite(*dto.longitude) ||
            *dto.longitude < -180 || *dto.longitude > 180)) {
            return ZH_WORDS_GETTER("waybill.validation.invalid-longitude");
        }

        return {};
    }
}// namespace waybillValidation
#endif // !_WAYBILLLOADUNLOADVALIDATION_