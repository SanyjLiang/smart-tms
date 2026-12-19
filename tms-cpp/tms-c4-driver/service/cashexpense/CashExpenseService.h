#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/29 10:00:00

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
#ifndef _CASHEXPENSESERVICE_H_
#define _CASHEXPENSESERVICE_H_

#include <cstdint>
#include <string>
#include "domain/dto/cashexpense/CashExpenseDTO.h"
#include "domain/query/cashexpense/CashExpenseQuery.h"

// Business logic for the cash expense module.
class CashExpenseService
{
public:
    // Query the cash expense list with the given filters and pagination.
    CashExpensePageDTO::Wrapper listAll(const CashExpenseQuery::Wrapper& query);
    // Query one cash expense detail by the cost ledger id.
    CashExpenseDTO::Wrapper getById(const std::string& id);
    // Add one cash expense and its cost ledger record in the same transaction.
    CashExpenseDTO::Wrapper addCash(const CashExpenseAddDTO::Wrapper& dto,
                                    int64_t createUserId,
                                    const std::string& createUserName);
    // Modify one cash expense and its cost ledger record in the same transaction.
    CashExpenseDTO::Wrapper modifyCash(const CashExpenseDTO::Wrapper& dto);
    static std::string modifyCashPay(const CashExpenseDTO::Wrapper& dto, CashExpenseDTO::Wrapper& out);
};

#endif // !_CASHEXPENSESERVICE_H_
