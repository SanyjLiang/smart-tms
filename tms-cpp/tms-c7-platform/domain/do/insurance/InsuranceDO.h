#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/24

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
#ifndef TMS_C7_PLATFORM_INSURANCE_DO_H
#define TMS_C7_PLATFORM_INSURANCE_DO_H

#include "../DoInclude.h"
#include <cstdint>

// 车辆或挂车的保单。
class InsuranceDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, insuranceId, InsuranceId);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::string, policyNumber, PolicyNumber);
    MYSQL_SYNTHESIZE(std::string, insuranceCompanyCode, InsuranceCompanyCode);
    MYSQL_SYNTHESIZE(std::int32_t, insuranceType, InsuranceType);
    MYSQL_SYNTHESIZE(std::int64_t, moduleId, ModuleId);
    // 投保对象类型：1 表示车辆，2 表示挂车。
    MYSQL_SYNTHESIZE(std::int32_t, moduleType, ModuleType);
    // 保险金额和保单费用均以十进制字符串绑定，保留到分。
    MYSQL_SYNTHESIZE(std::string, insuranceAmount, InsuranceAmount);
    MYSQL_SYNTHESIZE(std::string, policyInsuranceAmount, PolicyInsuranceAmount);
    MYSQL_SYNTHESIZE(std::string, effectDate, EffectDate);
    MYSQL_SYNTHESIZE(std::string, expireDate, ExpireDate);
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    MYSQL_SYNTHESIZE(std::string, enrollDate, EnrollDate);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(std::int32_t, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::int64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    InsuranceDO() : BaseDO("t_insurance")
    {
        MYSQL_ADD_FIELD_PK("insurance_id", "ll", insuranceId);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("policy_number", "s", policyNumber, false);
        MYSQL_ADD_FIELD_NULLABLE("insurance_company_code", "s", insuranceCompanyCode, false);
        MYSQL_ADD_FIELD_NULLABLE("insurance_type", "i", insuranceType, false);
        MYSQL_ADD_FIELD_NULLABLE("module_id", "ll", moduleId, false);
        MYSQL_ADD_FIELD_NULLABLE("module_type", "i", moduleType, false);
        MYSQL_ADD_FIELD_NULLABLE("insurance_amount", "s", insuranceAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("policy_insurance_amount", "s", policyInsuranceAmount, false);
        MYSQL_ADD_FIELD("effect_date", "s", effectDate);
        MYSQL_ADD_FIELD_NULLABLE("expire_date", "s", expireDate, false);
        MYSQL_ADD_FIELD("attachment", "s", attachment);
        MYSQL_ADD_FIELD("enroll_date", "s", enrollDate);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
        MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    // 字段取值函数保存了当前对象的地址，因此禁止移动对象。
    InsuranceDO(InsuranceDO&&) = delete;
    InsuranceDO& operator=(InsuranceDO&&) = delete;
};

using PtrInsuranceDO = std::shared_ptr<InsuranceDO>;

#endif
