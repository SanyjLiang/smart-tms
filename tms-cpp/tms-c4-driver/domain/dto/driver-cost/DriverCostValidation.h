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
#ifndef _DRIVER_COST_VALIDATION_H_
#define _DRIVER_COST_VALIDATION_H_

#include "oatpp/core/Types.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>

// 三个费用请求共用格式校验，不在这里查询数据库或判断单据状态。
namespace DriverCostValidation
{
    inline std::string validateId(const oatpp::String& value,
                                  const std::string& field, bool required = true)
    {
        if (!value)
            return required ? field + u8"不能为空" : "";
        if (value->empty())
            return field + u8"不能为空字符串";

        // 接口用字符串传输 ID，数据库为有符号 BIGINT，逐位检查以避免转换溢出。
        const std::uint64_t maxId = (std::numeric_limits<std::int64_t>::max)();
        std::uint64_t id = 0;
        for (unsigned char ch : *value)
        {
            if (ch < '0' || ch > '9')
                return field + u8"必须为正整数格式的 ID";
            const unsigned digit = ch - '0';
            if (id > (maxId - digit) / 10)
                return field + u8"超出 BIGINT 范围";
            id = id * 10 + digit;
        }
        return id == 0 ? field + u8"必须大于 0" : "";
    }

    inline std::string validatePayMode(const oatpp::Int32& payMode, int cardMode)
    {
        if (!payMode)
            return u8"payMode 不能为空";
        // 参考项目枚举：1 现金、2 油卡、3 ETC 卡。
        if (payMode != 1 && payMode != cardMode)
            return cardMode == 3 ? u8"payMode 只能为 1（现金）或 3（ETC卡）"
                                 : u8"payMode 只能为 1（现金）或 2（油卡）";
        return "";
    }

    inline std::string validateAmount(const oatpp::Float64& amount)
    {
        if (!amount)
            return u8"amount 不能为空";
        const double value = amount.getValue(0.0);
        if (!std::isfinite(value) || value < 0.01)
            return u8"amount 必须为不小于 0.01 的有限数值";
        // DECIMAL(20,4) 最多有 16 位整数；保持现有 Float64 接口类型。
        if (value >= 10000000000000000.0)
            return u8"amount 超出 DECIMAL(20,4) 范围";
        const double scaled = value * 10000.0;
        const double tolerance = (std::max)(1e-7,
            std::abs(scaled) * std::numeric_limits<double>::epsilon() * 2);
        if (std::abs(scaled - std::round(scaled)) > tolerance)
            return u8"amount 最多支持四位小数";
        return "";
    }

    inline std::string validateText(const oatpp::String& value, const std::string& field,
                                    std::size_t maxLength, bool required = false)
    {
        if (!value)
            return required ? field + u8"不能为空" : "";

        // 按 UTF-16 长度计数，与前端 maxlength 一致，中文字符不会按三个字节算。
        std::size_t length = 0;
        bool hasContent = false;
        for (std::size_t pos = 0; pos < value->size();)
        {
            const unsigned char first = (*value)[pos++];
            std::uint32_t cp = first;
            unsigned trailing = 0;
            std::uint32_t minimum = 0;
            if (first >= 0xC2 && first <= 0xDF)
            { cp = first & 0x1F; trailing = 1; minimum = 0x80; }
            else if (first >= 0xE0 && first <= 0xEF)
            { cp = first & 0x0F; trailing = 2; minimum = 0x800; }
            else if (first >= 0xF0 && first <= 0xF4)
            { cp = first & 0x07; trailing = 3; minimum = 0x10000; }
            else if (first >= 0x80)
                return field + u8"不是有效的 UTF-8 文本";
            for (unsigned i = 0; i < trailing; ++i)
            {
                if (pos >= value->size())
                    return field + u8"不是有效的 UTF-8 文本";
                const unsigned char next = (*value)[pos++];
                if ((next & 0xC0) != 0x80)
                    return field + u8"不是有效的 UTF-8 文本";
                cp = (cp << 6) | (next & 0x3F);
            }
            if (cp < minimum || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF))
                return field + u8"不是有效的 UTF-8 文本";
            if (cp == 0)
                return field + u8"不能包含空字符";
            const bool whitespace = cp == 0x20 || (cp >= 0x09 && cp <= 0x0D)
                || cp == 0x85 || cp == 0xA0 || cp == 0x1680
                || (cp >= 0x2000 && cp <= 0x200A) || cp == 0x2028 || cp == 0x2029
                || cp == 0x202F || cp == 0x205F || cp == 0x3000;
            hasContent = hasContent || !whitespace;
            length += cp > 0xFFFF ? 2 : 1;
            if (length > maxLength)
                return field + u8"长度不能超过 " + std::to_string(maxLength);
        }
        return required && !hasContent ? field + u8"不能为空或全为空白字符" : "";
    }

    inline std::string validateExpense(const oatpp::Float64& amount,
                                      const oatpp::String& attachment,
                                      const oatpp::String& remark)
    {
        std::string error = validateAmount(amount);
        if (!error.empty()) return error;
        // 凭证按现有 DTO 和原型必填，长度不超过数据库字段容量。
        error = validateText(attachment, "attachment", 1000, true);
        if (!error.empty()) return error;
        // 备注上限按当前原型约定为 140，数据库容量为 200。
        return validateText(remark, "remark", 140);
    }
}

#endif
