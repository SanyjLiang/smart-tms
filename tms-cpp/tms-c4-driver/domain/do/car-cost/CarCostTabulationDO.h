#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/25 10:00:00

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
#ifndef _CARCOSTTABULATION_DO_
#define _CARCOSTTABULATION_DO_

#include <cstdint>
#include "../DoInclude.h"

// Data object mapped to the t_car_cost_tabulation table.
class CarCostTabulationDO : public BaseDO
{
    // Tabulation id (primary key)
    MYSQL_SYNTHESIZE(int64_t, tabulationId, TabulationId);
    // Enterprise id
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // Waybill id
    MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
    // Self-owned car module id
    MYSQL_SYNTHESIZE(int64_t, moduleId, ModuleId);
    // Module type: 1 cash apply, 2 oil card recharge, 3 cash pay, 4 oil pay, 5 ETC pay, 6 urea pay
    MYSQL_SYNTHESIZE(int, moduleType, ModuleType);
    // Amount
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
    // Oil card id
    MYSQL_SYNTHESIZE(int64_t, oilCardId, OilCardId);
    // Create user type
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    // Create user type description
    MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
    // Create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // Update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    CarCostTabulationDO() : BaseDO("t_car_cost_tabulation")
    {
        MYSQL_ADD_FIELD_PK("tabulation_id", "ll", tabulationId);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
        MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
        MYSQL_ADD_FIELD("module_id", "ll", moduleId);
        MYSQL_ADD_FIELD("module_type", "i", moduleType);
        MYSQL_ADD_FIELD("amount", "d", amount);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("driver_id", "ll", driverId);
        MYSQL_ADD_FIELD("vehicle_id", "ll", vehicleId);
        MYSQL_ADD_FIELD("category_id", "ll", categoryId);
        MYSQL_ADD_FIELD("oil_card_id", "ll", oilCardId);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

typedef std::shared_ptr<CarCostTabulationDO> PtrCarCostTabulationDO;

#endif // !_CARCOSTTABULATION_DO_
