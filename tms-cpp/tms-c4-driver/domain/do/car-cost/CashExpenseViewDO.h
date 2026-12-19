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
#ifndef _CASHEXPENSEVIEW_DO_
#define _CASHEXPENSEVIEW_DO_

#include <cstdint>
#include "../DoInclude.h"

// Read-only data object for the cash expense list and detail queries.
// The fields come from joining the cost ledger with the cash pay detail.
class CashExpenseViewDO : public BaseDO
{
    // Cost ledger id
    MYSQL_SYNTHESIZE(int64_t, tabulationId, TabulationId);
    // Waybill id
    MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
    // Business id of the module record
    MYSQL_SYNTHESIZE(int64_t, moduleId, ModuleId);
    // Module type: 3 means cash pay
    MYSQL_SYNTHESIZE(int, moduleType, ModuleType);
    // Cost amount
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // Audit status
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    // Driver id
    MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
    // Vehicle id
    MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
    // Category id
    MYSQL_SYNTHESIZE(int64_t, categoryId, CategoryId);
    // Cost ledger create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // Cash pay id
    MYSQL_SYNTHESIZE(int64_t, cashPayId, CashPayId);
    // Cash pay remark
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // Cash pay attachment
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    // Category name
    MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
    // Payee name
    MYSQL_SYNTHESIZE(string, payee, Payee);
    // Cash pay create time, used as the cost date
    MYSQL_SYNTHESIZE(string, costTime, CostTime);

public:
    CashExpenseViewDO() : BaseDO("t_car_cost_tabulation") {}
};

typedef std::shared_ptr<CashExpenseViewDO> PtrCashExpenseViewDO;

#endif // !_CASHEXPENSEVIEW_DO_
