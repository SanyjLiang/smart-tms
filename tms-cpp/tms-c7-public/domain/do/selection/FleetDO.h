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

// Complete mapping of t_fleet.
class FleetDO : public BaseDO
{
    MYSQL_SYNTHESIZE(int64_t, fleetId, FleetId);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
    MYSQL_SYNTHESIZE(std::string, fleetName, FleetName);
    MYSQL_SYNTHESIZE(std::string, captainName, CaptainName);
    MYSQL_SYNTHESIZE(std::string, captainPhone, CaptainPhone);
    MYSQL_SYNTHESIZE(std::string, captainIdCard, CaptainIdCard);
    MYSQL_SYNTHESIZE(std::string, captainIdCardFrontPic, CaptainIdCardFrontPic);
    MYSQL_SYNTHESIZE(std::string, captainIdCardBackPic, CaptainIdCardBackPic);
    MYSQL_SYNTHESIZE(std::string, province, Province);
    MYSQL_SYNTHESIZE(std::string, provinceName, ProvinceName);
    MYSQL_SYNTHESIZE(std::string, city, City);
    MYSQL_SYNTHESIZE(std::string, cityName, CityName);
    MYSQL_SYNTHESIZE(std::string, district, District);
    MYSQL_SYNTHESIZE(std::string, districtName, DistrictName);
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
public:
    FleetDO() : BaseDO("t_fleet")
    {
        MYSQL_ADD_FIELD_PK("fleet_id", "ll", fleetId);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
        MYSQL_ADD_FIELD_NULLABLE("fleet_name", "s", fleetName, false);
        MYSQL_ADD_FIELD("captain_name", "s", captainName);
        MYSQL_ADD_FIELD("captain_phone", "s", captainPhone);
        MYSQL_ADD_FIELD("captain_id_card", "s", captainIdCard);
        MYSQL_ADD_FIELD("captain_id_card_front_pic", "s", captainIdCardFrontPic);
        MYSQL_ADD_FIELD("captain_id_card_back_pic", "s", captainIdCardBackPic);
        MYSQL_ADD_FIELD("province", "s", province);
        MYSQL_ADD_FIELD("province_name", "s", provinceName);
        MYSQL_ADD_FIELD("city", "s", city);
        MYSQL_ADD_FIELD("city_name", "s", cityName);
        MYSQL_ADD_FIELD("district", "s", district);
        MYSQL_ADD_FIELD("district_name", "s", districtName);
        MYSQL_ADD_FIELD("manager_id", "ll", managerId);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
        MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
    }

    // Field accessors capture this instance, so moving would leave stale bindings.
    FleetDO(FleetDO&&) = delete;
    FleetDO& operator=(FleetDO&&) = delete;
};
typedef std::shared_ptr<FleetDO> PtrFleetDO;
