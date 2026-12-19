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
#ifndef _CASHEXPENSE_DTO_
#define _CASHEXPENSE_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

// Data submitted by the client when adding a cash expense.
// Field defaults are used as Swagger request examples.
class CashExpenseAddDTO : public oatpp::DTO
{
    DTO_INIT(CashExpenseAddDTO, DTO);

    // Waybill id
    API_DTO_FIELD_DEFAULT(String, waybillId, ZH_WORDS_GETTER("cash-pay.field.waybillId"));

    // Driver id
    API_DTO_FIELD_REQUIRE(String, driverId, ZH_WORDS_GETTER("cash-pay.field.driverId"), true);

    // Vehicle id
    API_DTO_FIELD_REQUIRE(String, vehicleId, ZH_WORDS_GETTER("cash-pay.field.vehicleId"), true);

    // Cost category id
    API_DTO_FIELD_REQUIRE(String, costCategoryId, ZH_WORDS_GETTER("cash-pay.field.costCategoryId"), true);

    // Cash amount
    API_DTO_FIELD_REQUIRE(Float64, amount, ZH_WORDS_GETTER("cash-pay.field.amount"), true);

    // Cost date, format yyyy-MM-dd
    API_DTO_FIELD_DEFAULT(String, costDate, ZH_WORDS_GETTER("cash-pay.field.costDate"));

    // Remark
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("cash-pay.field.remark"));

    // Attachment file name
    API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("cash-pay.field.attachment"));

    // Check the required fields, the amount range and the cost date format.
    std::string validate()
    {
        if (!driverId || driverId->empty())
            return "driverId invalidate.";
        if (!vehicleId || vehicleId->empty())
            return "vehicleId invalidate.";
        if (!costCategoryId || costCategoryId->empty())
            return "costCategoryId invalidate.";
        if (!amount || amount.getValue(0) <= 0)
            return "amount invalidate.";
        if (costDate && !costDate->empty() && !isValidDate(costDate.getValue("")))
            return "costDate invalidate.";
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

// Full cash expense data returned to the client.
class CashExpenseDTO : public CashExpenseAddDTO
{
    DTO_INIT(CashExpenseDTO, CashExpenseAddDTO);

    // Cash pay id, primary key of the cash pay detail
    API_DTO_FIELD_REQUIRE(String, cashpayId, ZH_WORDS_GETTER("cash-pay.field.cashpayId"), true);

    // Tabulation id, primary key of the cost ledger
    API_DTO_FIELD_DEFAULT(String, tabulationId, ZH_WORDS_GETTER("cash-pay.field.tabulationId"));

    // Cost category name
    API_DTO_FIELD_DEFAULT(String, categoryName, ZH_WORDS_GETTER("cash-pay.field.categoryName"));

    // Audit status: 1 pending, 2 approved, 3 rejected
    API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("cash-pay.field.auditStatus"));

    // Module type: 3 means cash pay
    API_DTO_FIELD_DEFAULT(Int32, moduleType, ZH_WORDS_GETTER("cash-pay.field.moduleType"));

    // Business id of the module record, points to cashpayId
    API_DTO_FIELD_DEFAULT(String, moduleId, ZH_WORDS_GETTER("cash-pay.field.moduleId"));

    // Payee
    API_DTO_FIELD_DEFAULT(String, payee, ZH_WORDS_GETTER("cash-pay.field.payee"));

    // Create time
    API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("cash-pay.field.createTime"));

public:
    // Check the primary key and every provided field of the modify-cash-pay request.
    std::string validate()
    {
        if (!cashpayId || cashpayId->empty())
            return "cashpayId invalidate.";

        bool hasModifyField = false;
        if (waybillId && !waybillId->empty())
            hasModifyField = true;
        if (driverId && !driverId->empty())
            hasModifyField = true;
        if (vehicleId && !vehicleId->empty())
            hasModifyField = true;
        if (costCategoryId && !costCategoryId->empty())
            hasModifyField = true;
        if (amount)
        {
            if (amount.getValue(0) <= 0)
                return "amount invalidate.";
            hasModifyField = true;
        }
        if (costDate && !costDate->empty())
            hasModifyField = true;
        if (attachment && !attachment->empty())
            hasModifyField = true;
        if (remark && !remark->empty())
            hasModifyField = true;

        if (!hasModifyField)
            return "at least one field must be provided to modify";
        return "";
    }
};

// One page of cash expense records.
class CashExpensePageDTO : public PageDTO<CashExpenseDTO::Wrapper>
{
    DTO_INIT(CashExpensePageDTO, PageDTO<CashExpenseDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CASHEXPENSE_DTO_
