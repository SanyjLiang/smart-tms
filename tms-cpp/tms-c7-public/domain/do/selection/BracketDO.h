#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at https://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "../DoInclude.h"
#include <cstdint>

// Complete mapping of t_bracket.
class BracketDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, bracketId, BracketId);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
    MYSQL_SYNTHESIZE(std::string, bracketNo, BracketNo);
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
    MYSQL_SYNTHESIZE(std::string, weight, Weight);
    MYSQL_SYNTHESIZE(std::string, tonnage, Tonnage);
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
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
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
        MYSQL_ADD_FIELD("manager_id", "ll", managerId);
        MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
        MYSQL_ADD_FIELD("weight", "s", weight);
        MYSQL_ADD_FIELD("tonnage", "s", tonnage);
        MYSQL_ADD_FIELD("type", "s", type);
        MYSQL_ADD_FIELD("nature", "s", nature);
        MYSQL_ADD_FIELD("driving_license_pic", "s", drivingLicensePic);
        MYSQL_ADD_FIELD("driving_license_attachment", "s", drivingLicenseAttachment);
        MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
        MYSQL_ADD_FIELD("register_time", "dt", registerTime);
        MYSQL_ADD_FIELD("issue_time", "dt", issueTime);
        MYSQL_ADD_FIELD("expire_time", "dt", expireTime);
        MYSQL_ADD_FIELD("driving_license_ectype_pic", "s", drivingLicenseEctypePic);
        MYSQL_ADD_FIELD("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("owner", "s", owner);
        MYSQL_ADD_FIELD("owner_type", "i", ownerType);
        MYSQL_ADD_FIELD("address", "s", address);
        MYSQL_ADD_FIELD("vin", "s", vin);
        MYSQL_ADD_FIELD("plate_color_code", "i", plateColorCode);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
        MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    // Field accessors capture this instance, so moving would leave stale bindings.
    BracketDO(BracketDO&&) = delete;
    BracketDO& operator=(BracketDO&&) = delete;
};
typedef std::shared_ptr<BracketDO> PtrBracketDO;
