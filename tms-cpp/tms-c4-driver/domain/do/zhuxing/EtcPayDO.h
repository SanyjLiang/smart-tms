#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhuxing
 @Date: 2026/11/25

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
#ifndef ETC_PAY_DO_H
#define ETC_PAY_DO_H

#include "../DoInclude.h"
#include <cstdint>

/**
 * 自有车 ETC 支出数据库实体类，对应表 t_car_cost_etc_pay。
 */
class EtcPayDO : public BaseDO
{
    // ETC 支出ID，数据库主键，不自增。
    MYSQL_SYNTHESIZE(int64_t, etcPayId, EtcPayId);
    // 企业ID。
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // 运单ID，可为空。
    MYSQL_SYNTHESIZE(int64_t, waybillId, WaybillId);
    // 司机ID。
    MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
    // 车辆ID。
    MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
    // 费用分类ID。
    MYSQL_SYNTHESIZE(int64_t, categoryId, CategoryId);
    // 费用类型。
    MYSQL_SYNTHESIZE(int, costType, CostType);
    // 分类名字，最多100个字符。
    MYSQL_SYNTHESIZE(string, categoryName, CategoryName);
    // 支付方式。
    MYSQL_SYNTHESIZE(int, payMode, PayMode);
    // 支出金额，对应 DECIMAL(20,4)，沿用现有费用 DO 的 double 类型。
    // 二进制浮点数不能完整保留数据库十进制金额的精度。
    MYSQL_SYNTHESIZE(double, amount, Amount);
    // 附件，可为空，最多1000个字符。
    MYSQL_SYNTHESIZE(string, attachment, Attachment);
    // 备注，可为空，最多200个字符。
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // 审核状态。
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // 审核备注，可为空，最多200个字符。
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    // 创建人ID。
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // 创建人名字，最多100个字符。
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // 创建人类型。
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    // 创建人类型描述，最多100个字符。
    MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
    // 创建时间。
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 更新时间。
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 预留 ETC ID，暂不使用，可为空。
    MYSQL_SYNTHESIZE(int64_t, etcId, EtcId);

public:
    EtcPayDO() : BaseDO("t_car_cost_etc_pay")
    {
        MYSQL_ADD_FIELD_PK("etc_pay_id", "ll", etcPayId);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, true);
        MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
        MYSQL_ADD_FIELD_NULLABLE("category_id", "ll", categoryId, false);
        MYSQL_ADD_FIELD_NULLABLE("cost_type", "i", costType, false);
        MYSQL_ADD_FIELD_NULLABLE("category_name", "s", categoryName, false);
        MYSQL_ADD_FIELD_NULLABLE("pay_mode", "i", payMode, false);
        MYSQL_ADD_FIELD_NULLABLE("amount", "d", amount, false);
        MYSQL_ADD_FIELD_NULLABLE("attachment", "s", attachment, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("etc_id", "ll", etcId, true);
    }
};

typedef std::shared_ptr<EtcPayDO> PtrEtcPayDO;

#endif // ETC_PAY_DO_H
