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
#ifndef _CARCOSTCASHPAY_DO_
#define _CARCOSTCASHPAY_DO_

#include <cstdint>
#include "../DoInclude.h"

// Data object mapped to the t_car_cost_cash_pay table.
class CarCostCashPayDO : public BaseDO
{
    // Cash pay id (primary key)
    MYSQL_SYNTHESIZE(int64_t, cashPayId, CashPayId);
    // Enterprise id
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // Waybill id
    MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
    // Driver id
    MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
    // Vehicle id
    MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
    // Category id
    MYSQL_SYNTHESIZE(int64_t, categoryId, CategoryId);
    // Cost type
    MYSQL_SYNTHESIZE(int, costType, CostType);
    // Category name
    MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
    // Pay mode: 1 cash, 2 oil card, 3 ETC card
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
    // Pay amount
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // Attachment
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    // Remark
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // Audit status
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    // Create user id
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // Create user name
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // Create user type
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    // Create user type description
    MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
    // Create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // Update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);

public:
    CarCostCashPayDO() : BaseDO("t_car_cost_cash_pay")
    {
        MYSQL_ADD_FIELD_PK("cash_pay_id", "ll", cashPayId);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
        MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
        MYSQL_ADD_FIELD("driver_id", "ll", driverId);
        MYSQL_ADD_FIELD("vehicle_id", "ll", vehicleId);
        MYSQL_ADD_FIELD("category_id", "ll", categoryId);
        MYSQL_ADD_FIELD("cost_type", "i", costType);
        MYSQL_ADD_FIELD("category_name", "s", categoryName);
        MYSQL_ADD_FIELD("pay_mode", "i", payMode);
        MYSQL_ADD_FIELD("amount", "d", amount);
        MYSQL_ADD_FIELD("attachment", "s", attachment);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
    }
};

typedef std::shared_ptr<CarCostCashPayDO> PtrCarCostCashPayDO;

#endif // !_CARCOSTCASHPAY_DO_
