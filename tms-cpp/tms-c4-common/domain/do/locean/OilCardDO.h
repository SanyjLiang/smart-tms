#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: locean
 @Date: 2026/11/25 00:00:00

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
#ifndef C4_COMMON_LOCEAN_OIL_CARD_DO_H
#define C4_COMMON_LOCEAN_OIL_CARD_DO_H

#include <cstdint>
#include "../DoInclude.h"

class OilCardDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, oilCardId, OilCardId);
    // 关联的主卡 ID：0 表示未关联主卡。
    MYSQL_SYNTHESIZE(std::int64_t, masterOilCardId, MasterOilCardId);
    // 油卡号用字符串保存，避免丢失前导零。
    MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::int32_t, type, Type);
    MYSQL_SYNTHESIZE(std::int32_t, fuelType, FuelType);
    MYSQL_SYNTHESIZE(std::string, brand, Brand);
    MYSQL_SYNTHESIZE(std::string, purpose, Purpose);
    MYSQL_SYNTHESIZE(std::int64_t, receiveUserId, ReceiveUserId);
    // 当前持卡司机 ID。司机油卡列表的 driver_id 对应数据库的 use_driver_id；此列允许为 NULL。
    MYSQL_SYNTHESIZE(std::int64_t, useDriverId, UseDriverId);
    MYSQL_SYNTHESIZE(std::int64_t, useVehicleId, UseVehicleId);
    MYSQL_SYNTHESIZE(std::string, useTime, UseTime);
    // 以下四个金额字段对应 DECIMAL(9,2)，用十进制字符串保存，避免浮点数舍入。
    MYSQL_SYNTHESIZE(std::string, beginBalance, BeginBalance);
    MYSQL_SYNTHESIZE(std::string, balance, Balance);
    MYSQL_SYNTHESIZE(std::string, preDistributionBalance, PreDistributionBalance);
    MYSQL_SYNTHESIZE(std::string, preRechargeAmount, PreRechargeAmount);
    // 油卡密码仅用于表字段映射，不应写入列表响应或日志。
    MYSQL_SYNTHESIZE(std::string, password, Password);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::int32_t, fixedPointFlag, FixedPointFlag);
    // 禁用和软删除是两个独立状态，不能互相替代。
    MYSQL_SYNTHESIZE(std::int32_t, disabledFlag, DisabledFlag);
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    OilCardDO() : BaseDO("t_oil_card")
    {
        MYSQL_ADD_FIELD_PK("oil_card_id", "ll", oilCardId);
        MYSQL_ADD_FIELD_NULLABLE("master_oil_card_id", "ll", masterOilCardId, false);
        MYSQL_ADD_FIELD_NULLABLE("oil_card_no", "s", oilCardNo, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, true);
        MYSQL_ADD_FIELD_NULLABLE("type", "i", type, false);
        MYSQL_ADD_FIELD_NULLABLE("fuel_type", "i", fuelType, false);
        MYSQL_ADD_FIELD_NULLABLE("brand", "s", brand, true);
        MYSQL_ADD_FIELD_NULLABLE("purpose", "s", purpose, true);
        MYSQL_ADD_FIELD_NULLABLE("receive_user_id", "ll", receiveUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("use_driver_id", "ll", useDriverId, true);
        MYSQL_ADD_FIELD_NULLABLE("use_vehicle_id", "ll", useVehicleId, true);
        MYSQL_ADD_FIELD_NULLABLE("use_time", "dt", useTime, true);
        MYSQL_ADD_FIELD_NULLABLE("begin_balance", "s", beginBalance, false);
        MYSQL_ADD_FIELD_NULLABLE("balance", "s", balance, false);
        MYSQL_ADD_FIELD_NULLABLE("pre_distribution_balance", "s", preDistributionBalance, false);
        MYSQL_ADD_FIELD_NULLABLE("pre_recharge_amount", "s", preRechargeAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("password", "s", password, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("fixed_point_flag", "i", fixedPointFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "i", disabledFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }
};

typedef std::shared_ptr<OilCardDO> PtrOilCardDO;

#endif // C4_COMMON_LOCEAN_OIL_CARD_DO_H
