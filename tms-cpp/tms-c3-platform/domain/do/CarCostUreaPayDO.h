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
#ifndef _CARCOSTUREAPAYDO_H_
#define _CARCOSTUREAPAYDO_H_

#include "DoInclude.h"

#include <cstdint>
/*
 * Car cost urea payment DO, mapped from table t_car_cost_urea_pay.
 */
class CarCostUreaPayDO : public BaseDO {
    // Primary key, urea payment id
    MYSQL_SYNTHESIZE(uint64_t, ureaPayId, UreaPayId);
    // Enterprise id
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    // Waybill id
    MYSQL_SYNTHESIZE(uint64_t, waybillId, WaybillId);
    // Driver id
    MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
    // Vehicle id
    MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
    // Oil card id
    MYSQL_SYNTHESIZE(uint64_t, oilCardId, OilCardId);
    // Category id
    MYSQL_SYNTHESIZE(uint64_t, categoryId, CategoryId);
    // Cost type
    MYSQL_SYNTHESIZE(int, costType, CostType);
    // Category name
    MYSQL_SYNTHESIZE(std::string, categoryName, CategoryName);
    // Pay mode
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
    // Payment amount
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // Attachment
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    // Remark
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    // Audit status
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    // Creator id
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    // Creator name
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    // Creator type
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    // Creator type description
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    // Create time
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    // Update time
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);

public:
    CarCostUreaPayDO() : BaseDO("t_car_cost_urea_pay") {
        MYSQL_ADD_FIELD_PK("urea_pay_id", "ull", ureaPayId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("waybill_id", "ull", waybillId);
        MYSQL_ADD_FIELD("driver_id", "ull", driverId);
        MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
        MYSQL_ADD_FIELD("oil_card_id", "ull", oilCardId);
        MYSQL_ADD_FIELD("category_id", "ull", categoryId);
        MYSQL_ADD_FIELD("cost_type", "i", costType);
        MYSQL_ADD_FIELD("category_name", "s", categoryName);
        MYSQL_ADD_FIELD("pay_mode", "i", payMode);
        MYSQL_ADD_FIELD("amount", "d", amount);
        MYSQL_ADD_FIELD("attachment", "s", attachment);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
    }
};

typedef std::shared_ptr<CarCostUreaPayDO> PtrCarCostUreaPayDO;

#endif // !_CARCOSTUREAPAYDO_H_
