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
#ifndef _VEHICLE_DO_H_
#define _VEHICLE_DO_H_
#include <cstdint>
#include "../../DoInclude.h"

/**
 * Vehicle data object, mapped to table t_vehicle.
 */
class VehicleDO : public BaseDO
{
	// Primary key, Vehicle id
	MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
	// Enterprise id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Business mode
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// Shorthand
	MYSQL_SYNTHESIZE(string, shorthand, Shorthand);
	// Vehicle number
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	// Province
	MYSQL_SYNTHESIZE(uint32_t, province, Province);
	// Province name
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// City
	MYSQL_SYNTHESIZE(uint32_t, city, City);
	// City name
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// District
	MYSQL_SYNTHESIZE(uint32_t, district, District);
	// District name
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// Vehicle plate color code
	MYSQL_SYNTHESIZE(int, vehiclePlateColorCode, VehiclePlateColorCode);
	// Vehicle type
	MYSQL_SYNTHESIZE(string, vehicleType, VehicleType);
	// Gross mass
	MYSQL_SYNTHESIZE(double, grossMass, GrossMass);
	// Vehicle tonnage
	MYSQL_SYNTHESIZE(double, vehicleTonnage, VehicleTonnage);
	// Curb weight
	MYSQL_SYNTHESIZE(double, curbWeight, CurbWeight);
	// Traction weight
	MYSQL_SYNTHESIZE(double, tractionWeight, TractionWeight);
	// Gabarite
	MYSQL_SYNTHESIZE(string, gabarite, Gabarite);
	// Owner
	MYSQL_SYNTHESIZE(string, owner, Owner);
	// Owner type
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	// Vin
	MYSQL_SYNTHESIZE(string, vin, Vin);
	// License no
	MYSQL_SYNTHESIZE(string, licenseNo, LicenseNo);
	// Nature
	MYSQL_SYNTHESIZE(string, nature, Nature);
	// Engine number
	MYSQL_SYNTHESIZE(string, engineNumber, EngineNumber);
	// Vehicle registration certificate no
	MYSQL_SYNTHESIZE(string, vehicleRegistrationCertificateNo, VehicleRegistrationCertificateNo);
	// Vehicle energy type
	MYSQL_SYNTHESIZE(string, vehicleEnergyType, VehicleEnergyType);
	// Bracket id
	MYSQL_SYNTHESIZE(int64_t, bracketId, BracketId);
	// Driving license attachment
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	// Issuing organizations
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	// Register date
	MYSQL_SYNTHESIZE(string, registerDate, RegisterDate);
	// Issue date
	MYSQL_SYNTHESIZE(string, issueDate, IssueDate);
	// Expire date
	MYSQL_SYNTHESIZE(string, expireDate, ExpireDate);
	// Driving license ectype attachment
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	// Road transport certificate number
	MYSQL_SYNTHESIZE(string, roadTransportCertificateNumber, RoadTransportCertificateNumber);
	// Road transport certificate attachment
	MYSQL_SYNTHESIZE(string, roadTransportCertificateAttachment, RoadTransportCertificateAttachment);
	// Road transport business license number
	MYSQL_SYNTHESIZE(string, roadTransportBusinessLicenseNumber, RoadTransportBusinessLicenseNumber);
	// Road transport certificate expire date
	MYSQL_SYNTHESIZE(string, roadTransportCertificateExpireDate, RoadTransportCertificateExpireDate);
	// Road transport certificate start date
	MYSQL_SYNTHESIZE(string, roadTransportCertificateStartDate, RoadTransportCertificateStartDate);
	// Vehicle audit expire date
	MYSQL_SYNTHESIZE(string, vehicleAuditExpireDate, VehicleAuditExpireDate);
	// Rely enterprise name
	MYSQL_SYNTHESIZE(string, relyEnterpriseName, RelyEnterpriseName);
	// Rely enterprise attachment
	MYSQL_SYNTHESIZE(string, relyEnterpriseAttachment, RelyEnterpriseAttachment);
	// Rely enterprise expire date
	MYSQL_SYNTHESIZE(string, relyEnterpriseExpireDate, RelyEnterpriseExpireDate);
	// Rely enterprise business license attachment
	MYSQL_SYNTHESIZE(string, relyEnterpriseBusinessLicenseAttachment, RelyEnterpriseBusinessLicenseAttachment);
	// Rely enterprise unified social credit code
	MYSQL_SYNTHESIZE(string, relyEnterpriseUnifiedSocialCreditCode, RelyEnterpriseUnifiedSocialCreditCode);
	// Rely enterprise road transport business license number
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseNumber, RelyEnterpriseRoadTransportBusinessLicenseNumber);
	// Rely enterprise road transport business license attachment
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseAttachment, RelyEnterpriseRoadTransportBusinessLicenseAttachment);
	// Rely enterprise road transport business license issue date
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseIssueDate, RelyEnterpriseRoadTransportBusinessLicenseIssueDate);
	// Rely enterprise road transport business license expire date
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseExpireDate, RelyEnterpriseRoadTransportBusinessLicenseExpireDate);
	// Manager id
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// Model
	MYSQL_SYNTHESIZE(string, model, Model);
	// Receive user name
	MYSQL_SYNTHESIZE(string, receiveUserName, ReceiveUserName);
	// Receive bank name
	MYSQL_SYNTHESIZE(string, receiveBankName, ReceiveBankName);
	// Receive bank no
	MYSQL_SYNTHESIZE(string, receiveBankNo, ReceiveBankNo);
	// Remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// Audit remark
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// Audit status
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// Disabled flag
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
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
	VehicleDO() : BaseDO("t_vehicle")
	{
		MYSQL_ADD_FIELD_PK("vehicle_id", "ll", vehicleId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD_NULLABLE("shorthand", "s", shorthand, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_number", "s", vehicleNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("province", "ui", province, true);
		MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, true);
		MYSQL_ADD_FIELD_NULLABLE("city", "ui", city, true);
		MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, true);
		MYSQL_ADD_FIELD_NULLABLE("district", "ui", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_plate_color_code", "i", vehiclePlateColorCode, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_type", "s", vehicleType, true);
		MYSQL_ADD_FIELD_NULLABLE("gross_mass", "d", grossMass, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_tonnage", "d", vehicleTonnage, true);
		MYSQL_ADD_FIELD("curb_weight", "d", curbWeight);
		MYSQL_ADD_FIELD("traction_weight", "d", tractionWeight);
		MYSQL_ADD_FIELD_NULLABLE("gabarite", "s", gabarite, true);
		MYSQL_ADD_FIELD_NULLABLE("owner", "s", owner, true);
		MYSQL_ADD_FIELD_NULLABLE("owner_type", "i", ownerType, true);
		MYSQL_ADD_FIELD_NULLABLE("vin", "s", vin, true);
		MYSQL_ADD_FIELD_NULLABLE("license_no", "s", licenseNo, true);
		MYSQL_ADD_FIELD_NULLABLE("nature", "s", nature, true);
		MYSQL_ADD_FIELD_NULLABLE("engine_number", "s", engineNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_registration_certificate_no", "s", vehicleRegistrationCertificateNo, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_energy_type", "s", vehicleEnergyType, true);
		MYSQL_ADD_FIELD_NULLABLE("bracket_id", "ll", bracketId, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_attachment", "s", drivingLicenseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("issuing_organizations", "s", issuingOrganizations, true);
		MYSQL_ADD_FIELD_NULLABLE("register_date", "dt", registerDate, true);
		MYSQL_ADD_FIELD_NULLABLE("issue_date", "dt", issueDate, true);
		MYSQL_ADD_FIELD_NULLABLE("expire_date", "dt", expireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_number", "s", roadTransportCertificateNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_attachment", "s", roadTransportCertificateAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_business_license_number", "s", roadTransportBusinessLicenseNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_expire_date", "dt", roadTransportCertificateExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_start_date", "dt", roadTransportCertificateStartDate, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_audit_expire_date", "dt", vehicleAuditExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_name", "s", relyEnterpriseName, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_attachment", "s", relyEnterpriseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_expire_date", "dt", relyEnterpriseExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_business_license_attachment", "s", relyEnterpriseBusinessLicenseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_unified_social_credit_code", "s", relyEnterpriseUnifiedSocialCreditCode, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_number", "s", relyEnterpriseRoadTransportBusinessLicenseNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_attachment", "s", relyEnterpriseRoadTransportBusinessLicenseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_issue_date", "dt", relyEnterpriseRoadTransportBusinessLicenseIssueDate, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_expire_date", "dt", relyEnterpriseRoadTransportBusinessLicenseExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
		MYSQL_ADD_FIELD_NULLABLE("model", "s", model, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_user_name", "s", receiveUserName, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_bank_name", "s", receiveBankName, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_bank_no", "s", receiveBankNo, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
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

typedef std::shared_ptr<VehicleDO> PtrVehicleDO;

#endif // !_VEHICLE_DO_H_
