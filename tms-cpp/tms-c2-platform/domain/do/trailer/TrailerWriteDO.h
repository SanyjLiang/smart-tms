#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#include "../DoInclude.h"
#include <cstdint>

// Columns used by the trailer create and edit forms.
class TrailerWriteDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, bracketId, BracketId);
    MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
    MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
    MYSQL_SYNTHESIZE(std::string, bracketNo, BracketNo);
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::string, owner, Owner);
    MYSQL_SYNTHESIZE(std::string, nature, Nature);
    MYSQL_SYNTHESIZE(std::string, vin, Vin);
    MYSQL_SYNTHESIZE(std::string, type, Type);
    MYSQL_SYNTHESIZE(int, plateColorCode, PlateColorCode);
    MYSQL_SYNTHESIZE(std::string, weight, Weight);
    MYSQL_SYNTHESIZE(std::string, tonnage, Tonnage);
    MYSQL_SYNTHESIZE(std::string, registerTime, RegisterTime);
    MYSQL_SYNTHESIZE(std::string, issueTime, IssueTime);
    MYSQL_SYNTHESIZE(std::string, drivingLicenseAttachment, DrivingLicenseAttachment);
    MYSQL_SYNTHESIZE(std::string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
public:
    TrailerWriteDO() : BaseDO("t_bracket")
    {
        MYSQL_ADD_FIELD_PK("bracket_id", "ll", bracketId);
        MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
        MYSQL_ADD_FIELD_NULLABLE("business_mode", "i", businessMode, false);
        MYSQL_ADD_FIELD_NULLABLE("bracket_no", "s", bracketNo, false);
        MYSQL_ADD_FIELD("manager_id", "ll", managerId);
        MYSQL_ADD_FIELD("owner", "s", owner);
        MYSQL_ADD_FIELD("nature", "s", nature);
        MYSQL_ADD_FIELD("vin", "s", vin);
        MYSQL_ADD_FIELD("type", "s", type);
        MYSQL_ADD_FIELD("plate_color_code", "i", plateColorCode);
        MYSQL_ADD_FIELD("weight", "s", weight);
        MYSQL_ADD_FIELD("tonnage", "s", tonnage);
        MYSQL_ADD_FIELD("register_time", "dt", registerTime);
        MYSQL_ADD_FIELD("issue_time", "dt", issueTime);
        MYSQL_ADD_FIELD("driving_license_attachment", "s", drivingLicenseAttachment);
        MYSQL_ADD_FIELD("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
        MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
        MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
    }

    TrailerWriteDO(TrailerWriteDO&&) = delete;
    TrailerWriteDO& operator=(TrailerWriteDO&&) = delete;
};
