#pragma once
#ifndef _DRIVER_DO_
#define _DRIVER_DO_

#include "../DoInclude.h"
#include <cstdint>

class DriverDO : public BaseDO
{
	MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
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
	MYSQL_SYNTHESIZE(string, drivingLicense, DrivingLicense);
	MYSQL_SYNTHESIZE(string, idCardFrontPic, IdCardFrontPic);
	MYSQL_SYNTHESIZE(string, idCardBackPic, IdCardBackPic);
	MYSQL_SYNTHESIZE(string, issue, Issue);
	MYSQL_SYNTHESIZE(int, idCardEndlessFlag, IdCardEndlessFlag);
	MYSQL_SYNTHESIZE(string, idCardEffectiveStartDate, IdCardEffectiveStartDate);
	MYSQL_SYNTHESIZE(string, idCardEffectiveEndDate, IdCardEffectiveEndDate);
	MYSQL_SYNTHESIZE(string, drivingLicenseNo, DrivingLicenseNo);
	MYSQL_SYNTHESIZE(string, drivingLicenseFrontPic, DrivingLicenseFrontPic);
	MYSQL_SYNTHESIZE(string, drivingLicenseBackPic, DrivingLicenseBackPic);
	MYSQL_SYNTHESIZE(string, licenseFirstGetDate, LicenseFirstGetDate);
	MYSQL_SYNTHESIZE(string, validPeriodFrom, ValidPeriodFrom);
	MYSQL_SYNTHESIZE(string, validPeriodTo, ValidPeriodTo);
	MYSQL_SYNTHESIZE(int, drivingLicenseEndlessFlag, DrivingLicenseEndlessFlag);
	MYSQL_SYNTHESIZE(string, vehicleClass, VehicleClass);
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	MYSQL_SYNTHESIZE(string, qualificationCertificatePic, QualificationCertificatePic);
	MYSQL_SYNTHESIZE(string, qualificationCertificate, QualificationCertificate);
	MYSQL_SYNTHESIZE(string, qualificationCertificateStartDate, QualificationCertificateStartDate);
	MYSQL_SYNTHESIZE(string, qualificationCertificateEndDate, QualificationCertificateEndDate);
	MYSQL_SYNTHESIZE(std::int64_t, managerId, ManagerId);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(int, status, Status);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	MYSQL_SYNTHESIZE(int, idCardLicenseStatus, IdCardLicenseStatus);
	MYSQL_SYNTHESIZE(string, lastLoginTime, LastLoginTime);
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
	DriverDO() : BaseDO("t_driver")
	{
		MYSQL_ADD_FIELD_PK("driver_id", "ll", driverId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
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
		MYSQL_ADD_FIELD("birthday", "s", birthday);
		MYSQL_ADD_FIELD("driving_license", "s", drivingLicense);
		MYSQL_ADD_FIELD("id_card_front_pic", "s", idCardFrontPic);
		MYSQL_ADD_FIELD("id_card_back_pic", "s", idCardBackPic);
		MYSQL_ADD_FIELD("issue", "s", issue);
		MYSQL_ADD_FIELD("id_card_endless_flag", "i", idCardEndlessFlag);
		MYSQL_ADD_FIELD("id_card_effective_start_date", "s", idCardEffectiveStartDate);
		MYSQL_ADD_FIELD("id_card_effective_end_date", "s", idCardEffectiveEndDate);
		MYSQL_ADD_FIELD("driving_license_no", "s", drivingLicenseNo);
		MYSQL_ADD_FIELD("driving_license_front_pic", "s", drivingLicenseFrontPic);
		MYSQL_ADD_FIELD("driving_license_back_pic", "s", drivingLicenseBackPic);
		MYSQL_ADD_FIELD("license_first_get_date", "s", licenseFirstGetDate);
		MYSQL_ADD_FIELD("valid_period_from", "s", validPeriodFrom);
		MYSQL_ADD_FIELD("valid_period_to", "s", validPeriodTo);
		MYSQL_ADD_FIELD("driving_license_endless_flag", "i", drivingLicenseEndlessFlag);
		MYSQL_ADD_FIELD("vehicle_class", "s", vehicleClass);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
		MYSQL_ADD_FIELD("qualification_certificate_pic", "s", qualificationCertificatePic);
		MYSQL_ADD_FIELD("qualification_certificate", "s", qualificationCertificate);
		MYSQL_ADD_FIELD("qualification_certificate_start_date", "s", qualificationCertificateStartDate);
		MYSQL_ADD_FIELD("qualification_certificate_end_date", "s", qualificationCertificateEndDate);
		MYSQL_ADD_FIELD("manager_id", "ll", managerId);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("status", "i", status);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("id_card_license_status", "i", idCardLicenseStatus);
		MYSQL_ADD_FIELD("last_login_time", "s", lastLoginTime);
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

typedef std::shared_ptr<DriverDO> PtrDriverDO;

#endif