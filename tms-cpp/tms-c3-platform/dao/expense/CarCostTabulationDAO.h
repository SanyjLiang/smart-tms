#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/25 23:55:00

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
#ifndef _CAR_COST_TABULATION_DAO_H_
#define _CAR_COST_TABULATION_DAO_H_

#include "BaseDAO.h"
#include "domain/do/CarCostTabulationListDO.h"
#include "domain/do/CarCostTabulationDetailDO.h"
#include "domain/query/CarCostTabulationQuery.h"

/*
 * Data access of the car-cost list, detail and audit endpoints.
 * Reads use explicit column lists; the audit write uses a single transaction
 * that updates both the tabulation row and its module detail row.
 */
class CarCostTabulationDAO : public BaseDAO
{
private:
    // Join fragment of the module detail table, resolved from module_type
    struct DetailJoin {
        std::string from;           // LEFT JOIN clause of the detail table
        std::string oilConsumption; // select expression, NULL unless module type 4
        std::string attachment;     // select expression, NULL for t_oa_cost_apply
    };

    // Builds the WHERE clause and pushes bind parameters in the same order
    std::string buildCondition(const CarCostTabulationQuery::Wrapper& query, SqlParams& params);
    // Resolves which detail table has to be joined for the given module type
    DetailJoin resolveDetail(int32_t moduleType);
    // Resolves table name and primary key column of the module detail table
    void resolveDetailTable(int32_t moduleType, std::string& table, std::string& keyColumn);

public:
    // Counts the rows matching the filter, without joining the detail table
    uint64_t count(const CarCostTabulationQuery::Wrapper& query);
    // Selects one page with all display columns
    std::list<CarCostTabulationListDO> selectWithPage(const CarCostTabulationQuery::Wrapper& query);
    // Selects one detail row by the module key (module id + module type)
    std::list<CarCostTabulationDetailDO> selectDetail(int64_t moduleId, int32_t moduleType);
    // Audits one row in a single transaction: resolves the module key from the
    // tabulation row, then updates both the tabulation and its detail table.
    // The audit_status=1 guard makes the state machine atomic.
    // Returns 1 on success, 0 when the row is missing or already audited, -1 on db error.
    int audit(int64_t tabulationId, int32_t status, const std::string& remark);
};

#endif // !_CAR_COST_TABULATION_DAO_H_
