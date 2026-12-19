#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: T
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
#ifndef _DRIVER_DO_H_
#define _DRIVER_DO_H_
#include <cstdint>
#include "../DoInclude.h"

/**
 * Driver data object, mapped to table t_driver.
 */
class DriverDO : public BaseDO
{
	// Primary key, Driver id
	MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Driver name
	MYSQL_SYNTHESIZE(string, driverName, DriverName);
	// Telephone
	MYSQL_SYNTHESIZE(string, telephone, Telephone);
	// Business mode
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// Shorthand code
	MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
	// Emergency contact name
	MYSQL_SYNTHESIZE(string, emergencyContactName, EmergencyContactName);
	// Emergency contact phone
	MYSQL_SYNTHESIZE(string, emergencyContactPhone, EmergencyContactPhone);
	// Home address
	MYSQL_SYNTHESIZE(string, homeAddress, HomeAddress);
	// Photo
	MYSQL_SYNTHESIZE(string, photo, Photo);
	// National
	MYSQL_SYNTHESIZE(string, national, National);
	// Gender
	MYSQL_SYNTHESIZE(bool, gender, Gender);
	// Birthday
	MYSQL_SYNTHESIZE(string, birthday, Birthday);
	// Driving license
	MYSQL_SYNTHESIZE(string, drivingLicense, DrivingLicense);
	// Id card front pic
	MYSQL_SYNTHESIZE(string, idCardFrontPic, IdCardFrontPic);
	// Id card back pic
	MYSQL_SYNTHESIZE(string, idCardBackPic, IdCardBackPic);
	// Issue
	MYSQL_SYNTHESIZE(string, issue, Issue);
	// Id card endless flag
	MYSQL_SYNTHESIZE(bool, idCardEndlessFlag, IdCardEndlessFlag);
	// Id card effective start date
	MYSQL_SYNTHESIZE(string, idCardEffectiveStartDate, IdCardEffectiveStartDate);
	// Id card effective end date
	MYSQL_SYNTHESIZE(string, idCardEffectiveEndDate, IdCardEffectiveEndDate);
	// Driving license no
	MYSQL_SYNTHESIZE(string, drivingLicenseNo, DrivingLicenseNo);
	// Driving license front pic
	MYSQL_SYNTHESIZE(string, drivingLicenseFrontPic, DrivingLicenseFrontPic);
	// Driving license back pic
	MYSQL_SYNTHESIZE(string, drivingLicenseBackPic, DrivingLicenseBackPic);
	// License first get date
	MYSQL_SYNTHESIZE(string, licenseFirstGetDate, LicenseFirstGetDate);
	// Valid period from
	MYSQL_SYNTHESIZE(string, validPeriodFrom, ValidPeriodFrom);
	// Valid period to
	MYSQL_SYNTHESIZE(string, validPeriodTo, ValidPeriodTo);
	// Driving license endless flag
	MYSQL_SYNTHESIZE(bool, drivingLicenseEndlessFlag, DrivingLicenseEndlessFlag);
	// Vehicle class
	MYSQL_SYNTHESIZE(string, vehicleClass, VehicleClass);
	// Issuing organizations
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	// Qualification certificate pic
	MYSQL_SYNTHESIZE(string, qualificationCertificatePic, QualificationCertificatePic);
	// Qualification certificate
	MYSQL_SYNTHESIZE(string, qualificationCertificate, QualificationCertificate);
	// Qualification certificate start date
	MYSQL_SYNTHESIZE(string, qualificationCertificateStartDate, QualificationCertificateStartDate);
	// Qualification certificate end date
	MYSQL_SYNTHESIZE(string, qualificationCertificateEndDate, QualificationCertificateEndDate);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Status
	MYSQL_SYNTHESIZE(int, status, Status);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Audit remark
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// Id card license status
	MYSQL_SYNTHESIZE(bool, idCardLicenseStatus, IdCardLicenseStatus);
	// Last login time
	MYSQL_SYNTHESIZE(string, lastLoginTime, LastLoginTime);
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
	DriverDO() : BaseDO("t_driver")
	{
		MYSQL_ADD_FIELD_PK("driver_id", "ll", driverId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("driver_name", "s", driverName);
		MYSQL_ADD_FIELD("telephone", "s", telephone);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD_NULLABLE("shorthand_code", "s", shorthandCode, true);
		MYSQL_ADD_FIELD_NULLABLE("emergency_contact_name", "s", emergencyContactName, true);
		MYSQL_ADD_FIELD_NULLABLE("emergency_contact_phone", "s", emergencyContactPhone, true);
		MYSQL_ADD_FIELD_NULLABLE("home_address", "s", homeAddress, true);
		MYSQL_ADD_FIELD_NULLABLE("photo", "s", photo, true);
		MYSQL_ADD_FIELD_NULLABLE("national", "s", national, true);
		MYSQL_ADD_FIELD_NULLABLE("gender", "b", gender, true);
		MYSQL_ADD_FIELD_NULLABLE("birthday", "dt", birthday, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license", "s", drivingLicense, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card_front_pic", "s", idCardFrontPic, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card_back_pic", "s", idCardBackPic, true);
		MYSQL_ADD_FIELD_NULLABLE("issue", "s", issue, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card_endless_flag", "b", idCardEndlessFlag, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card_effective_start_date", "dt", idCardEffectiveStartDate, true);
		MYSQL_ADD_FIELD_NULLABLE("id_card_effective_end_date", "dt", idCardEffectiveEndDate, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_no", "s", drivingLicenseNo, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_front_pic", "s", drivingLicenseFrontPic, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_back_pic", "s", drivingLicenseBackPic, true);
		MYSQL_ADD_FIELD_NULLABLE("license_first_get_date", "dt", licenseFirstGetDate, true);
		MYSQL_ADD_FIELD_NULLABLE("valid_period_from", "dt", validPeriodFrom, true);
		MYSQL_ADD_FIELD_NULLABLE("valid_period_to", "dt", validPeriodTo, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_endless_flag", "b", drivingLicenseEndlessFlag, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_class", "s", vehicleClass, true);
		MYSQL_ADD_FIELD_NULLABLE("issuing_organizations", "s", issuingOrganizations, true);
		MYSQL_ADD_FIELD_NULLABLE("qualification_certificate_pic", "s", qualificationCertificatePic, true);
		MYSQL_ADD_FIELD_NULLABLE("qualification_certificate", "s", qualificationCertificate, true);
		MYSQL_ADD_FIELD_NULLABLE("qualification_certificate_start_date", "dt", qualificationCertificateStartDate, true);
		MYSQL_ADD_FIELD_NULLABLE("qualification_certificate_end_date", "dt", qualificationCertificateEndDate, true);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD("status", "i", status);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("id_card_license_status", "b", idCardLicenseStatus);
		MYSQL_ADD_FIELD_NULLABLE("last_login_time", "dt", lastLoginTime, true);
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

typedef std::shared_ptr<DriverDO> PtrDriverDO;

#endif // !_DRIVER_DO_H_
