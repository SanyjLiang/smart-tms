#pragma once

#include <cstdint>
#include "../DoInclude.h"

class DriverDO : public BaseDO
{
	MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
	MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(std::string, driverName, DriverName);
	MYSQL_SYNTHESIZE(std::string, telephone, Telephone);
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
	MYSQL_SYNTHESIZE(std::string, emergencyContactName, EmergencyContactName);
	MYSQL_SYNTHESIZE(std::string, emergencyContactPhone, EmergencyContactPhone);
	MYSQL_SYNTHESIZE(std::string, homeAddress, HomeAddress);
	MYSQL_SYNTHESIZE(std::string, photo, Photo);
	MYSQL_SYNTHESIZE(std::string, national, National);
	MYSQL_SYNTHESIZE(int, gender, Gender);
	MYSQL_SYNTHESIZE(std::string, birthday, Birthday);
	MYSQL_SYNTHESIZE(std::string, drivingLicense, DrivingLicense);
	MYSQL_SYNTHESIZE(std::string, idCardFrontPic, IdCardFrontPic);
	MYSQL_SYNTHESIZE(std::string, idCardBackPic, IdCardBackPic);
	MYSQL_SYNTHESIZE(std::string, issue, Issue);
	MYSQL_SYNTHESIZE(int, idCardEndlessFlag, IdCardEndlessFlag);
	MYSQL_SYNTHESIZE(std::string, idCardEffectiveStartDate, IdCardEffectiveStartDate);
	MYSQL_SYNTHESIZE(std::string, idCardEffectiveEndDate, IdCardEffectiveEndDate);
	MYSQL_SYNTHESIZE(std::string, drivingLicenseNo, DrivingLicenseNo);
	MYSQL_SYNTHESIZE(std::string, drivingLicenseFrontPic, DrivingLicenseFrontPic);
	MYSQL_SYNTHESIZE(std::string, drivingLicenseBackPic, DrivingLicenseBackPic);
	MYSQL_SYNTHESIZE(std::string, licenseFirstGetDate, LicenseFirstGetDate);
	MYSQL_SYNTHESIZE(std::string, validPeriodFrom, ValidPeriodFrom);
	MYSQL_SYNTHESIZE(std::string, validPeriodTo, ValidPeriodTo);
	MYSQL_SYNTHESIZE(int, drivingLicenseEndlessFlag, DrivingLicenseEndlessFlag);
	MYSQL_SYNTHESIZE(std::string, vehicleClass, VehicleClass);
	MYSQL_SYNTHESIZE(std::string, issuingOrganizations, IssuingOrganizations);
	MYSQL_SYNTHESIZE(std::string, qualificationCertificatePic, QualificationCertificatePic);
	MYSQL_SYNTHESIZE(std::string, qualificationCertificate, QualificationCertificate);
	MYSQL_SYNTHESIZE(std::string, qualificationCertificateStartDate, QualificationCertificateStartDate);
	MYSQL_SYNTHESIZE(std::string, qualificationCertificateEndDate, QualificationCertificateEndDate);
	MYSQL_SYNTHESIZE(std::int64_t, managerId, ManagerId);
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	MYSQL_SYNTHESIZE(int, status, Status);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
	MYSQL_SYNTHESIZE(int, idCardLicenseStatus, IdCardLicenseStatus);
	MYSQL_SYNTHESIZE(std::string, lastLoginTime, LastLoginTime);
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
	MYSQL_SYNTHESIZE(std::int64_t, updateUserId, UpdateUserId);
	MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
	DriverDO() : BaseDO("t_driver")
	{
		MYSQL_ADD_FIELD_PK("driver_id", "ll", driverId);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("driver_name", "s", driverName, false);
		MYSQL_ADD_FIELD_NULLABLE("telephone", "s", telephone, false);
		MYSQL_ADD_FIELD_NULLABLE("business_mode", "i", businessMode, false);
		MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
		MYSQL_ADD_FIELD("emergency_contact_name", "s", emergencyContactName);
		MYSQL_ADD_FIELD("emergency_contact_phone", "s", emergencyContactPhone);
		MYSQL_ADD_FIELD("home_address", "s", homeAddress);
		MYSQL_ADD_FIELD("photo", "s", photo);
		MYSQL_ADD_FIELD("national", "s", national);
		MYSQL_ADD_FIELD("gender", "i", gender);
		MYSQL_ADD_FIELD("birthday", "dt", birthday);
		MYSQL_ADD_FIELD("driving_license", "s", drivingLicense);
		MYSQL_ADD_FIELD("id_card_front_pic", "s", idCardFrontPic);
		MYSQL_ADD_FIELD("id_card_back_pic", "s", idCardBackPic);
		MYSQL_ADD_FIELD("issue", "s", issue);
		MYSQL_ADD_FIELD("id_card_endless_flag", "i", idCardEndlessFlag);
		MYSQL_ADD_FIELD("id_card_effective_start_date", "dt", idCardEffectiveStartDate);
		MYSQL_ADD_FIELD("id_card_effective_end_date", "dt", idCardEffectiveEndDate);
		MYSQL_ADD_FIELD("driving_license_no", "s", drivingLicenseNo);
		MYSQL_ADD_FIELD("driving_license_front_pic", "s", drivingLicenseFrontPic);
		MYSQL_ADD_FIELD("driving_license_back_pic", "s", drivingLicenseBackPic);
		MYSQL_ADD_FIELD("license_first_get_date", "dt", licenseFirstGetDate);
		MYSQL_ADD_FIELD("valid_period_from", "dt", validPeriodFrom);
		MYSQL_ADD_FIELD("valid_period_to", "dt", validPeriodTo);
		MYSQL_ADD_FIELD("driving_license_endless_flag", "i", drivingLicenseEndlessFlag);
		MYSQL_ADD_FIELD("vehicle_class", "s", vehicleClass);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
		MYSQL_ADD_FIELD("qualification_certificate_pic", "s", qualificationCertificatePic);
		MYSQL_ADD_FIELD("qualification_certificate", "s", qualificationCertificate);
		MYSQL_ADD_FIELD("qualification_certificate_start_date", "dt", qualificationCertificateStartDate);
		MYSQL_ADD_FIELD("qualification_certificate_end_date", "dt", qualificationCertificateEndDate);
		MYSQL_ADD_FIELD("manager_id", "ll", managerId);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("status", "i", status, false);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD_NULLABLE("id_card_license_status", "i", idCardLicenseStatus, false);
		MYSQL_ADD_FIELD("last_login_time", "dt", lastLoginTime);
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
};

using PtrDriverDO = std::shared_ptr<DriverDO>;
