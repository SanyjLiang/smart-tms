#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Tanglong
 @Date: 2026/11/25 16:38:39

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
#ifndef _FLEET_DO_H_
#define _FLEET_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Fleet data object, mapped to table t_fleet.
 */
class FleetDO : public BaseDO
{
	// Primary key, Fleet id
	MYSQL_SYNTHESIZE(int64_t, fleetId, FleetId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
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
	// Province
	MYSQL_SYNTHESIZE(string, province, Province);
	// Province name
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// City
	MYSQL_SYNTHESIZE(string, city, City);
	// City name
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// District
	MYSQL_SYNTHESIZE(string, district, District);
	// District name
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Audit remark
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// Deleted flag
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Update user id
	MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
	// Update user name
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	FleetDO() : BaseDO("t_fleet")
	{
		MYSQL_ADD_FIELD_PK("fleet_id", "ll", fleetId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("shorthand_code", "s", shorthandCode, true);
		MYSQL_ADD_FIELD("fleet_name", "s", fleetName);
		MYSQL_ADD_FIELD_NULLABLE("captain_name", "s", captainName, true);
		MYSQL_ADD_FIELD_NULLABLE("captain_phone", "s", captainPhone, true);
		MYSQL_ADD_FIELD_NULLABLE("captain_id_card", "s", captainIdCard, true);
		MYSQL_ADD_FIELD_NULLABLE("captain_id_card_front_pic", "s", captainIdCardFrontPic, true);
		MYSQL_ADD_FIELD_NULLABLE("captain_id_card_back_pic", "s", captainIdCardBackPic, true);
		MYSQL_ADD_FIELD_NULLABLE("province", "s", province, true);
		MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, true);
		MYSQL_ADD_FIELD_NULLABLE("city", "s", city, true);
		MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, true);
		MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("deleted_flag", "b", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ll", updateUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("update_user_name", "s", updateUserName, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<FleetDO> PtrFleetDO;

#endif // !_FLEET_DO_H_
