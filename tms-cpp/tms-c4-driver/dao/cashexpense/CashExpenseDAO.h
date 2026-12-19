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
#ifndef _CASHEXPENSEDAO_H_
#define _CASHEXPENSEDAO_H_

#include "BaseDAO.h"
#include "domain/do/car-cost/CashExpenseViewDO.h"
#include "domain/do/car-cost/CarCostCategoryDO.h"
#include "domain/query/cashexpense/CashExpenseQuery.h"

// Data access object for the cash expense module.
// Only query methods are declared here; insert operations use the inherited BaseDAO methods.
class CashExpenseDAO : public BaseDAO
{
private:
    // Build the WHERE clause from the query conditions and collect the bound parameters.
    std::string queryConditionBuilder(const CashExpenseQuery::Wrapper& query, SqlParams& params);
public:
    // Count the cash expense rows that match the conditions.
    uint64_t count(const CashExpenseQuery::Wrapper& query);
    // Select one page of cash expense rows that match the conditions.
    std::list<PtrCashExpenseViewDO> selectWithPage(const CashExpenseQuery::Wrapper& query);
    // Select one cash expense row by the cost ledger id.
    PtrCashExpenseViewDO selectById(int64_t tabulationId);
    // Select the cost ledger id by the cash pay id.
    int64_t selectTabulationIdByCashPayId(int64_t cashPayId);
    // Select one cost category by id, excluding deleted rows.
    PtrCarCostCategoryDO selectCategoryById(int64_t categoryId);
};

#endif // !_CASHEXPENSEDAO_H_
