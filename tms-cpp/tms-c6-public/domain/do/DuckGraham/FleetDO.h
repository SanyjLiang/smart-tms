#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:52:32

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
#ifndef _FLEET_DO_
#define _FLEET_DO_
#include "../DoInclude.h"

/**
 * 示例数据库实体类
 */
class FleetDO : public BaseDO
{
    // Fleet id
    MYSQL_SYNTHESIZE(long long, fleetId, FleetId);
    // Enterprise id
    MYSQL_SYNTHESIZE(long long, enterpriseId, EnterpriseId);
    // Shorthand code
    MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
    // Fleet name
    MYSQL_SYNTHESIZE(string, fleetName, FleetName);
    // Captain name
    MYSQL_SYNTHESIZE(string, captainName, CaptainName);
    // Captain phone
    MYSQL_SYNTHESIZE(string, captainPhone, CaptainPhone);
    // Captain id card
    MYSQL_SYNTHESIZE(string, captainIdCard, CaptainIdCard);
    // Captain id card front pic
    MYSQL_SYNTHESIZE(string, captainIdCardFrontPic, CaptainIdCardFrontPic);
    // Captain id card back pic
    MYSQL_SYNTHESIZE(string, captainIdCardBackPic, CaptainIdCardBackPic);
    // Province code
    MYSQL_SYNTHESIZE(string, province, Province);
    // Province name
    MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
    // City code
    MYSQL_SYNTHESIZE(string, city, City);
    // City name
    MYSQL_SYNTHESIZE(string, cityName, CityName);
    // District code
    MYSQL_SYNTHESIZE(string, district, District);
    // District name
    MYSQL_SYNTHESIZE(string, districtName, DistrictName);
    // Manager id
    MYSQL_SYNTHESIZE(long long, managerId, ManagerId);
    // Remark
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // Audit status
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    // Audit remark
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    // Deleted flag
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // Create user id
    MYSQL_SYNTHESIZE(long long, createUserId, CreateUserId);
    // Create user name
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // Update user id
    MYSQL_SYNTHESIZE(long long, updateUserId, UpdateUserId);
    // Update user name
    MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
    // Update time
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // Create time
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    FleetDO() : BaseDO("t_fleet")
    {
        MYSQL_ADD_FIELD_PK("fleet_id", "l", fleetId);
        MYSQL_ADD_FIELD("enterprise_id", "l", enterpriseId);
        MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
        MYSQL_ADD_FIELD("fleet_name", "s", fleetName);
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
        MYSQL_ADD_FIELD("manager_id", "l", managerId);
        MYSQL_ADD_FIELD("remark", "s", remark);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "l", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("update_user_id", "l", updateUserId);
        MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
        MYSQL_ADD_FIELD("update_time", "s", updateTime);
        MYSQL_ADD_FIELD("create_time", "s", createTime);
    }
};


// 给FleetDO智能指针设定一个别名方便使用
typedef std::shared_ptr<FleetDO> PtrFleetDO;
#endif // !_FLEET_DO_
