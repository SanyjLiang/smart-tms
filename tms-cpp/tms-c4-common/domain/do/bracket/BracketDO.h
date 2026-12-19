#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 Licensed under the Apache License, Version 2.0 (the "License").
 You may not use this file except in compliance with the License.
 You may obtain a copy of the License at

     https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/

#include "../DoInclude.h"
#include <cstdint>

class BracketDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, bracketId, BracketId);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
    MYSQL_SYNTHESIZE(std::string, bracketNo, BracketNo);
    MYSQL_SYNTHESIZE(std::int64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
    MYSQL_SYNTHESIZE(double, weight, Weight);
    MYSQL_SYNTHESIZE(double, tonnage, Tonnage);
    MYSQL_SYNTHESIZE(std::string, type, Type);
    MYSQL_SYNTHESIZE(std::string, nature, Nature);
    MYSQL_SYNTHESIZE(std::string, drivingLicensePic, DrivingLicensePic);
    MYSQL_SYNTHESIZE(std::string, drivingLicenseAttachment, DrivingLicenseAttachment);
    MYSQL_SYNTHESIZE(std::string, issuingOrganizations, IssuingOrganizations);
    MYSQL_SYNTHESIZE(std::string, registerTime, RegisterTime);
    MYSQL_SYNTHESIZE(std::string, issueTime, IssueTime);
    MYSQL_SYNTHESIZE(std::string, expireTime, ExpireTime);
    MYSQL_SYNTHESIZE(std::string, drivingLicenseEctypePic, DrivingLicenseEctypePic);
    MYSQL_SYNTHESIZE(std::string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(std::string, owner, Owner);
    MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
    MYSQL_SYNTHESIZE(std::string, address, Address);
    MYSQL_SYNTHESIZE(std::string, vin, Vin);
    MYSQL_SYNTHESIZE(int, plateColorCode, PlateColorCode);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(std::int64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    BracketDO() : BaseDO("t_bracket")
    {
        MYSQL_ADD_FIELD_PK("bracket_id", "ll", bracketId);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("business_mode", "i", businessMode, false);
        MYSQL_ADD_FIELD_NULLABLE("bracket_no", "s", bracketNo, false);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
        MYSQL_ADD_FIELD_NULLABLE("shorthand_code", "s", shorthandCode, true);
        MYSQL_ADD_FIELD_NULLABLE("weight", "d", weight, true);
        MYSQL_ADD_FIELD_NULLABLE("tonnage", "d", tonnage, true);
        MYSQL_ADD_FIELD_NULLABLE("type", "s", type, true);
        MYSQL_ADD_FIELD_NULLABLE("nature", "s", nature, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_pic", "s", drivingLicensePic, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_attachment", "s", drivingLicenseAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("issuing_organizations", "s", issuingOrganizations, true);
        MYSQL_ADD_FIELD_NULLABLE("register_time", "dt", registerTime, true);
        MYSQL_ADD_FIELD_NULLABLE("issue_time", "dt", issueTime, true);
        MYSQL_ADD_FIELD_NULLABLE("expire_time", "dt", expireTime, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_ectype_pic", "s", drivingLicenseEctypePic, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
        MYSQL_ADD_FIELD_NULLABLE("owner", "s", owner, true);
        MYSQL_ADD_FIELD_NULLABLE("owner_type", "i", ownerType, true);
        MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
        MYSQL_ADD_FIELD_NULLABLE("vin", "s", vin, true);
        MYSQL_ADD_FIELD_NULLABLE("plate_color_code", "i", plateColorCode, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ll", updateUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("update_user_name", "s", updateUserName, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    // Field getters are bound to this object.
    BracketDO(BracketDO&&) = delete;
    BracketDO& operator=(BracketDO&&) = delete;
};

using PtrBracketDO = std::shared_ptr<BracketDO>;
