#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Andy
 @Date: 2026/11/23 19:45:00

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
#ifndef _CARCOSTTABULATIONDO_H_
#define _CARCOSTTABULATIONDO_H_

#include "DoInclude.h"

#include <cstdint>
/*
 * Car cost tabulation DO, mapped from table t_car_cost_tabulation.
 */
class CarCostTabulationDO : public BaseDO {
    // Primary key, self-owned vehicle cost list id
    MYSQL_SYNTHESIZE(uint64_t, tabulationId, TabulationId);
    // Enterprise id
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    // Waybill id
    MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
    // Self-owned vehicle module id
    MYSQL_SYNTHESIZE(uint64_t, moduleId, ModuleId);
    // Self-owned vehicle module type
    MYSQL_SYNTHESIZE(int, moduleType, ModuleType);
    // Amount
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // Audit status
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    // Driver id
    MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
    // Vehicle id
    MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
    // Category id
    MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
    // Oil card id
    MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
    // Creator type
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    // Creator type description
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    // Create time
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // Update time
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    CarCostTabulationDO() : BaseDO("t_car_cost_tabulation") {
        MYSQL_ADD_FIELD_PK("tabulation_id", "ull", tabulationId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
        MYSQL_ADD_FIELD("module_id", "ull", moduleId);
        MYSQL_ADD_FIELD("module_type", "i", moduleType);
        MYSQL_ADD_FIELD("amount", "d", amount);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("driver_id", "ull", driverId);
        MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
        MYSQL_ADD_FIELD("category_id", "ull", categoryId);
        MYSQL_ADD_FIELD("oil_card_id", "ull", oilCardId);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<CarCostTabulationDO> PtrCarCostTabulationDO;

#endif // !_CARCOSTTABULATIONDO_H_
