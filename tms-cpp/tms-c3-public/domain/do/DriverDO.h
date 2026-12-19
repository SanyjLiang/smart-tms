#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:51:41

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
#ifndef _DRIVER_DO_
#define _DRIVER_DO_
#include "DoInclude.h"

#include <cstdint>
/**
 * t_driver数据库实体类
 */
class DriverDO : public BaseDO {
	// ---------- 基础信息 ----------
	MYSQL_SYNTHESIZE(uint64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(string, driverName, DriverName);
	MYSQL_SYNTHESIZE(string, telephone, Telephone);
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
	MYSQL_SYNTHESIZE(string, emergencyContactName, EmergencyContactName);
	MYSQL_SYNTHESIZE(string, emergencyContactPhone, EmergencyContactPhone);
	MYSQL_SYNTHESIZE(string, homeAddress, HomeAddress);
	MYSQL_SYNTHESIZE(string, photo, Photo);
	MYSQL_SYNTHESIZE(string, national, National);
	MYSQL_SYNTHESIZE(int, gender, Gender);
	MYSQL_SYNTHESIZE(string, birthday, Birthday);

	// ---------- 身份证 ----------
	MYSQL_SYNTHESIZE(string, drivingLicense, DrivingLicense);
	MYSQL_SYNTHESIZE(string, idCardFrontPic, IdCardFrontPic);
	MYSQL_SYNTHESIZE(string, idCardBackPic, IdCardBackPic);
	MYSQL_SYNTHESIZE(string, issue, Issue);
	MYSQL_SYNTHESIZE(int, idCardEndlessFlag, IdCardEndlessFlag);
	MYSQL_SYNTHESIZE(string, idCardEffectiveStartDate, IdCardEffectiveStartDate);
	MYSQL_SYNTHESIZE(string, idCardEffectiveEndDate, IdCardEffectiveEndDate);

	// ---------- 驾驶证 ----------
	MYSQL_SYNTHESIZE(string, drivingLicenseNo, DrivingLicenseNo);
	MYSQL_SYNTHESIZE(string, drivingLicenseFrontPic, DrivingLicenseFrontPic);
	MYSQL_SYNTHESIZE(string, drivingLicenseBackPic, DrivingLicenseBackPic);
	MYSQL_SYNTHESIZE(string, licenseFirstGetDate, LicenseFirstGetDate);
	MYSQL_SYNTHESIZE(string, validPeriodFrom, ValidPeriodFrom);
	MYSQL_SYNTHESIZE(string, validPeriodTo, ValidPeriodTo);
	MYSQL_SYNTHESIZE(int, drivingLicenseEndlessFlag, DrivingLicenseEndlessFlag);
	MYSQL_SYNTHESIZE(string, vehicleClass, VehicleClass);
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);

	// ---------- 从业资格证 ----------
	MYSQL_SYNTHESIZE(string, qualificationCertificatePic, QualificationCertificatePic);
	MYSQL_SYNTHESIZE(string, qualificationCertificate, QualificationCertificate);
	MYSQL_SYNTHESIZE(string, qualificationCertificateStartDate, QualificationCertificateStartDate);
	MYSQL_SYNTHESIZE(string, qualificationCertificateEndDate, QualificationCertificateEndDate);

	// ---------- 其他业务字段 ----------
	MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(int, status, Status);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	MYSQL_SYNTHESIZE(int, idCardLicenseStatus, IdCardLicenseStatus);
	MYSQL_SYNTHESIZE(string, lastLoginTime, LastLoginTime);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);

	// ---------- 创建/更新人及时间 ----------
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	DriverDO() : BaseDO("t_driver") {
		MYSQL_ADD_FIELD_PK("driver_id", "ull", driverId);

		// ---------- 基础信息 ----------
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("driver_name", "s", driverName);
		MYSQL_ADD_FIELD("telephone", "s", telephone);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
		MYSQL_ADD_FIELD("emergency_contact_name", "s", emergencyContactName);
		MYSQL_ADD_FIELD("emergency_contact_phone", "s", emergencyContactPhone);
		MYSQL_ADD_FIELD("home_address", "s", homeAddress);
		MYSQL_ADD_FIELD("photo", "s", photo);
		MYSQL_ADD_FIELD("national", "s", national);
		MYSQL_ADD_FIELD("gender", "i", gender);
		MYSQL_ADD_FIELD("birthday", "dt", birthday);

		// ---------- 身份证 ----------
		MYSQL_ADD_FIELD("driving_license", "s", drivingLicense);
		MYSQL_ADD_FIELD("id_card_front_pic", "s", idCardFrontPic);
		MYSQL_ADD_FIELD("id_card_back_pic", "s", idCardBackPic);
		MYSQL_ADD_FIELD("issue", "s", issue);
		MYSQL_ADD_FIELD("id_card_endless_flag", "i", idCardEndlessFlag);
		MYSQL_ADD_FIELD("id_card_effective_start_date", "dt", idCardEffectiveStartDate);
		MYSQL_ADD_FIELD("id_card_effective_end_date", "dt", idCardEffectiveEndDate);

		// ---------- 驾驶证 ----------
		MYSQL_ADD_FIELD("driving_license_no", "s", drivingLicenseNo);
		MYSQL_ADD_FIELD("driving_license_front_pic", "s", drivingLicenseFrontPic);
		MYSQL_ADD_FIELD("driving_license_back_pic", "s", drivingLicenseBackPic);
		MYSQL_ADD_FIELD("license_first_get_date", "dt", licenseFirstGetDate);
		MYSQL_ADD_FIELD("valid_period_from", "dt", validPeriodFrom);
		MYSQL_ADD_FIELD("valid_period_to", "dt", validPeriodTo);
		MYSQL_ADD_FIELD("driving_license_endless_flag", "i", drivingLicenseEndlessFlag);
		MYSQL_ADD_FIELD("vehicle_class", "s", vehicleClass);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);

		// ---------- 从业资格证 ----------
		MYSQL_ADD_FIELD("qualification_certificate_pic", "s", qualificationCertificatePic);
		MYSQL_ADD_FIELD("qualification_certificate", "s", qualificationCertificate);
		MYSQL_ADD_FIELD("qualification_certificate_start_date", "dt", qualificationCertificateStartDate);
		MYSQL_ADD_FIELD("qualification_certificate_end_date", "dt", qualificationCertificateEndDate);

		// ---------- 其他业务字段 ----------
		MYSQL_ADD_FIELD("manager_id", "ull", managerId);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("status", "i", status);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("id_card_license_status", "i", idCardLicenseStatus);
		MYSQL_ADD_FIELD("last_login_time", "dt", lastLoginTime);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);

		// ---------- 创建/更新人及时间 ----------
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("update_user_id", "ull", updateUserId);
		MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

typedef std::shared_ptr<DriverDO> PtrDriverDO;
#endif // !_DRIVER_DO_