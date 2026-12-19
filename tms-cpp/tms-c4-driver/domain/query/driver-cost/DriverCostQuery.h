#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/26 10:00:00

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
#ifndef _DRIVERCOSTQUERY_H_
#define _DRIVERCOSTQUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

// Query conditions for the unified driver cost list.
// pageIndex and pageSize are inherited from PageQuery.
class DriverCostQuery : public PageQuery
{
    DTO_INIT(DriverCostQuery, PageQuery);

    // Cost type: 1 cash apply, 2 oil card recharge, 3 cash pay, 4 oil pay, 5 ETC pay, 6 urea pay
    DTO_FIELD(Int32, costType);
    DTO_FIELD_INFO(costType) {
        info->description = ZH_WORDS_GETTER("driver-cost.field.costType");
    }

    // Audit status: 1 pending, 2 approved, 3 rejected
    DTO_FIELD(Int32, auditStatus);
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("driver-cost.field.auditStatus");
    }

    // Search keyword, matches waybill number or plate number
    DTO_FIELD(String, keyword);
    DTO_FIELD_INFO(keyword) {
        info->description = ZH_WORDS_GETTER("driver-cost.field.keyword");
    }

    // Cost date range, start boundary, format yyyy-MM-dd
    DTO_FIELD(String, startDate);
    DTO_FIELD_INFO(startDate) {
        info->description = ZH_WORDS_GETTER("driver-cost.field.startDate");
    }

    // Cost date range, end boundary, format yyyy-MM-dd
    DTO_FIELD(String, endDate);
    DTO_FIELD_INFO(endDate) {
        info->description = ZH_WORDS_GETTER("driver-cost.field.endDate");
    }

public:
    // Validate the pagination, filter values and cost date range conditions.
    std::string validate()
    {
        if (pageIndex.getValue(0) < 1)
            return "pageIndex invalidate.";
        if (pageSize.getValue(0) < 1 || pageSize.getValue(0) > 100)
            return "pageSize invalidate.";
        if (costType && (costType.getValue(0) < 1 || costType.getValue(0) > 6))
            return "costType invalidate.";
        if (auditStatus && (auditStatus.getValue(0) < 1 || auditStatus.getValue(0) > 3))
            return "auditStatus invalidate.";

        const std::string start = startDate ? startDate.getValue("") : "";
        const std::string end = endDate ? endDate.getValue("") : "";
        if (!start.empty() && !isValidDate(start))
            return "startDate invalidate.";
        if (!end.empty() && !isValidDate(end))
            return "endDate invalidate.";
        if (!start.empty() && !end.empty() && start > end)
            return "date range invalidate.";
        return "";
    }

private:
    // Check whether the text matches the yyyy-MM-dd format and is a real date.
    static bool isValidDate(const std::string& text)
    {
        if (text.size() != 10) return false;
        if (text[4] != '-' || text[7] != '-') return false;
        for (size_t i = 0; i < text.size(); ++i)
        {
            if (i == 4 || i == 7) continue;
            if (text[i] < '0' || text[i] > '9') return false;
        }
        const int year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 + (text[2] - '0') * 10 + (text[3] - '0');
        const int month = (text[5] - '0') * 10 + (text[6] - '0');
        const int day = (text[8] - '0') * 10 + (text[9] - '0');
        if (month < 1 || month > 12 || day < 1) return false;
        static const int DAYS_IN_MONTH[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        int maxDay = DAYS_IN_MONTH[month - 1];
        if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
            maxDay = 29;
        return day <= maxDay;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVERCOSTQUERY_H_
