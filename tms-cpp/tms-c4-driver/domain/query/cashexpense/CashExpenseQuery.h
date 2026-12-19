#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/22 10:00:00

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
#ifndef _CASHEXPENSEQUERY_H_
#define _CASHEXPENSEQUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

// Query conditions for the cash expense list.
// pageIndex and pageSize are inherited from PageQuery and carry default values.
class CashExpenseQuery : public PageQuery
{
    DTO_INIT(CashExpenseQuery, PageQuery);

    // Waybill id, exact match
    DTO_FIELD(String, waybillId);
    DTO_FIELD_INFO(waybillId) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.waybillId");
    }

    // Driver id, exact match
    DTO_FIELD(String, driverId);
    DTO_FIELD_INFO(driverId) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.driverId");
    }

    // Vehicle id, exact match
    DTO_FIELD(String, vehicleId);
    DTO_FIELD_INFO(vehicleId) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.vehicleId");
    }

    // Cost category id, exact match
    DTO_FIELD(String, costCategoryId);
    DTO_FIELD_INFO(costCategoryId) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.costCategoryId");
    }

    // Audit status: 1 pending, 2 approved, 3 rejected
    DTO_FIELD(Int32, auditStatus);
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.auditStatus");
    }

    // Cost date range, start boundary
    DTO_FIELD(String, startDate);
    DTO_FIELD_INFO(startDate) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.startDate");
    }

    // Cost date range, end boundary
    DTO_FIELD(String, endDate);
    DTO_FIELD_INFO(endDate) {
        info->description = ZH_WORDS_GETTER("cash-pay.field.endDate");
    }

public:
    // Validate the pagination, audit status and cost date range conditions.
    std::string validate()
    {
        if (pageIndex.getValue(0) < 1)
            return "pageIndex invalidate.";
        if (pageSize.getValue(0) < 1 || pageSize.getValue(0) > 100)
            return "pageSize invalidate.";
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
#endif // !_CASHEXPENSEQUERY_H_
