#pragma once

/*
 Copyright Zero One Star. All rights reserved.
 @Author: c4 team
 @Date: 2026/11/25
*/
#ifndef _DRIVER_DO_H_
#define _DRIVER_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Driver table domain object.
 */
class DriverDO : public BaseDO
{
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
    MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(string, remark, Remark);
    MYSQL_SYNTHESIZE(int, status, Status);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(int, idCardLicenseStatus, IdCardLicenseStatus);
    MYSQL_SYNTHESIZE(string, lastLoginTime, LastLoginTime);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    DriverDO() : BaseDO("t_driver")
    {
        MYSQL_ADD_FIELD_PK("driver_id", "ull", driverId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("driver_name", "s", driverName);
        MYSQL_ADD_FIELD("telephone", "s", telephone);
        MYSQL_ADD_FIELD("business_mode", "i", businessMode);
        MYSQL_ADD_FIELD_NULLABLE("shorthand_code", "s", shorthandCode, true);
        MYSQL_ADD_FIELD_NULLABLE("emergency_contact_name", "s", emergencyContactName, true);
        MYSQL_ADD_FIELD_NULLABLE("emergency_contact_phone", "s", emergencyContactPhone, true);
        MYSQL_ADD_FIELD_NULLABLE("home_address", "s", homeAddress, true);
        MYSQL_ADD_FIELD_NULLABLE("photo", "s", photo, true);
        MYSQL_ADD_FIELD_NULLABLE("national", "s", national, true);
        MYSQL_ADD_FIELD_NULLABLE("gender", "i", gender, true);
        MYSQL_ADD_FIELD_NULLABLE("birthday", "dt", birthday, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license", "s", drivingLicense, true);
        MYSQL_ADD_FIELD_NULLABLE("id_card_front_pic", "s", idCardFrontPic, true);
        MYSQL_ADD_FIELD_NULLABLE("id_card_back_pic", "s", idCardBackPic, true);
        MYSQL_ADD_FIELD_NULLABLE("issue", "s", issue, true);
        MYSQL_ADD_FIELD_NULLABLE("id_card_endless_flag", "i", idCardEndlessFlag, true);
        MYSQL_ADD_FIELD_NULLABLE("id_card_effective_start_date", "dt", idCardEffectiveStartDate, true);
        MYSQL_ADD_FIELD_NULLABLE("id_card_effective_end_date", "dt", idCardEffectiveEndDate, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_no", "s", drivingLicenseNo, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_front_pic", "s", drivingLicenseFrontPic, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_back_pic", "s", drivingLicenseBackPic, true);
        MYSQL_ADD_FIELD_NULLABLE("license_first_get_date", "dt", licenseFirstGetDate, true);
        MYSQL_ADD_FIELD_NULLABLE("valid_period_from", "dt", validPeriodFrom, true);
        MYSQL_ADD_FIELD_NULLABLE("valid_period_to", "dt", validPeriodTo, true);
        MYSQL_ADD_FIELD_NULLABLE("driving_license_endless_flag", "i", drivingLicenseEndlessFlag, true);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_class", "s", vehicleClass, true);
        MYSQL_ADD_FIELD_NULLABLE("issuing_organizations", "s", issuingOrganizations, true);
        MYSQL_ADD_FIELD_NULLABLE("qualification_certificate_pic", "s", qualificationCertificatePic, true);
        MYSQL_ADD_FIELD_NULLABLE("qualification_certificate", "s", qualificationCertificate, true);
        MYSQL_ADD_FIELD_NULLABLE("qualification_certificate_start_date", "dt", qualificationCertificateStartDate, true);
        MYSQL_ADD_FIELD_NULLABLE("qualification_certificate_end_date", "dt", qualificationCertificateEndDate, true);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD("status", "i", status);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
        MYSQL_ADD_FIELD("id_card_license_status", "i", idCardLicenseStatus);
        MYSQL_ADD_FIELD_NULLABLE("last_login_time", "dt", lastLoginTime, true);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
        MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
        MYSQL_ADD_FIELD_NULLABLE("update_user_id", "ull", updateUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("update_user_name", "s", updateUserName, true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DriverDO> PtrDriverDO;

#endif // _DRIVER_DO_H_
