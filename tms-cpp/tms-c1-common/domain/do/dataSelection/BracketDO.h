#pragma once
#ifndef _BRACKET_DO_
#define _BRACKET_DO_

#include "../DoInclude.h"
#include <cstdint>

class BracketDO : public BaseDO
{
	MYSQL_SYNTHESIZE(std::int64_t, bracketId, BracketId);
	MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	MYSQL_SYNTHESIZE(string, bracketNo, BracketNo);
	MYSQL_SYNTHESIZE(std::int64_t, managerId, ManagerId);
	MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
	MYSQL_SYNTHESIZE(double, weight, Weight);
	MYSQL_SYNTHESIZE(double, tonnage, Tonnage);
	MYSQL_SYNTHESIZE(string, type, Type);
	MYSQL_SYNTHESIZE(string, nature, Nature);
	MYSQL_SYNTHESIZE(string, drivingLicensePic, DrivingLicensePic);
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	MYSQL_SYNTHESIZE(string, registerTime, RegisterTime);
	MYSQL_SYNTHESIZE(string, issueTime, IssueTime);
	MYSQL_SYNTHESIZE(string, expireTime, ExpireTime);
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypePic, DrivingLicenseEctypePic);
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	MYSQL_SYNTHESIZE(string, owner, Owner);
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	MYSQL_SYNTHESIZE(string, address, Address);
	MYSQL_SYNTHESIZE(string, vin, Vin);
	MYSQL_SYNTHESIZE(int, plateColorCode, PlateColorCode);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(std::int64_t, updateUserId, UpdateUserId);
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
	BracketDO() : BaseDO("t_bracket")
	{
		MYSQL_ADD_FIELD_PK("bracket_id", "ll", bracketId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("bracket_no", "s", bracketNo);
		MYSQL_ADD_FIELD("manager_id", "ll", managerId);
		MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
		MYSQL_ADD_FIELD("weight", "d", weight);
		MYSQL_ADD_FIELD("tonnage", "d", tonnage);
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("nature", "s", nature);
		MYSQL_ADD_FIELD("driving_license_pic", "s", drivingLicensePic);
		MYSQL_ADD_FIELD("driving_license_attachment", "s", drivingLicenseAttachment);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
		MYSQL_ADD_FIELD("register_time", "s", registerTime);
		MYSQL_ADD_FIELD("issue_time", "s", issueTime);
		MYSQL_ADD_FIELD("expire_time", "s", expireTime);
		MYSQL_ADD_FIELD("driving_license_ectype_pic", "s", drivingLicenseEctypePic);
		MYSQL_ADD_FIELD("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("owner", "s", owner);
		MYSQL_ADD_FIELD("owner_type", "i", ownerType);
		MYSQL_ADD_FIELD("address", "s", address);
		MYSQL_ADD_FIELD("vin", "s", vin);
		MYSQL_ADD_FIELD("plate_color_code", "i", plateColorCode);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
		MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

typedef std::shared_ptr<BracketDO> PtrBracketDO;

#endif