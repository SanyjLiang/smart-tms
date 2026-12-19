#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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
#include "DriverCostValidation.h"
#include <charconv>

namespace UreaPayAmount
{
    // 汇总表只有两位小数；按已确认的接口规则拒绝更多小数，不静默舍入。
    inline std::string format(const oatpp::Float64& amount, std::string& decimal)
    {
        const auto error = DriverCostValidation::validateAmount(amount);
        if (!error.empty()) return error;
        char buffer[64];
        const auto result = std::to_chars(buffer, buffer + sizeof(buffer), amount.getValue(0), std::chars_format::fixed);
        if (result.ec != std::errc()) return u8"amount 金额无法转换";
        decimal.assign(buffer, result.ptr);
        const auto point = decimal.find('.');
        if (point == std::string::npos) decimal += ".00";
        else
        {
            const auto digits = decimal.size() - point - 1;
            if (digits > 2) return u8"amount 尿素金额最多保留2位小数";
            decimal.append(2 - digits, '0');
        }
        return "";
    }

    inline std::string validate(const oatpp::Float64& amount)
    {
        std::string decimal;
        return format(amount, decimal);
    }
}
