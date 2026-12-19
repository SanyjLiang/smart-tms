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
#ifndef _BRACKET_DO_H_
#define _BRACKET_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Bracket data object, mapped to table t_bracket.
 */
class BracketDO : public BaseDO
{
	// Primary key, Bracket id
	MYSQL_SYNTHESIZE(int64_t, bracketId, BracketId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Business mode
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// Bracket no
	MYSQL_SYNTHESIZE(string, bracketNo, BracketNo);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Shorthand code
	MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
	// Weight
	MYSQL_SYNTHESIZE(double, weight, Weight);
	// Tonnage
	MYSQL_SYNTHESIZE(double, tonnage, Tonnage);
	// Type
	MYSQL_SYNTHESIZE(string, type, Type);
	// Nature
	MYSQL_SYNTHESIZE(string, nature, Nature);
	// Driving license pic
	MYSQL_SYNTHESIZE(string, drivingLicensePic, DrivingLicensePic);
	// Driving license attachment
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	// Issuing organizations
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	// Register time
	MYSQL_SYNTHESIZE(string, registerTime, RegisterTime);
	// Issue time
	MYSQL_SYNTHESIZE(string, issueTime, IssueTime);
	// Expire time
	MYSQL_SYNTHESIZE(string, expireTime, ExpireTime);
	// Driving license ectype pic
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypePic, DrivingLicenseEctypePic);
	// Driving license ectype attachment
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Audit remark
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// Owner
	MYSQL_SYNTHESIZE(string, owner, Owner);
	// Owner type
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	// Address
	MYSQL_SYNTHESIZE(string, address, Address);
	// Vin
	MYSQL_SYNTHESIZE(string, vin, Vin);
	// Plate color code
	MYSQL_SYNTHESIZE(int, plateColorCode, PlateColorCode);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Deleted flag
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Create user id
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create user type
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// Create user type desc
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// Update user id
	MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
	// Update user name
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	// Update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// Create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	BracketDO() : BaseDO("t_bracket")
	{
		MYSQL_ADD_FIELD_PK("bracket_id", "ll", bracketId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("bracket_no", "s", bracketNo);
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
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD_NULLABLE("owner", "s", owner, true);
		MYSQL_ADD_FIELD_NULLABLE("owner_type", "i", ownerType, true);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("vin", "s", vin, true);
		MYSQL_ADD_FIELD_NULLABLE("plate_color_code", "i", plateColorCode, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("deleted_flag", "b", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ll", updateUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("update_user_name", "s", updateUserName, true);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<BracketDO> PtrBracketDO;

#endif // !_BRACKET_DO_H_
