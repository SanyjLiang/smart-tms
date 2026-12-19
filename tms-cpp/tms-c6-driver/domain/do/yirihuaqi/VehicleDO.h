#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/26 22:00:00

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
#ifndef _VEHICLEDO_H_
#define _VEHICLEDO_H_
#include "../DoInclude.h"

/**
 * Vehicle data entity.
 * Mapped from t_vehicle, one member per column.
 */
class VehicleDO : public BaseDO
{
	// vehicle id
	MYSQL_SYNTHESIZE(string, vehicleId, VehicleId);
	// enterprise id
	MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);
	// business mode
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// shorthand code
	MYSQL_SYNTHESIZE(string, shorthand, Shorthand);
	// vehicle number (plate number)
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	// province area code
	MYSQL_SYNTHESIZE(int, province, Province);
	// province name
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// city area code
	MYSQL_SYNTHESIZE(int, city, City);
	// city name
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// district area code of the vehicle registration place
	MYSQL_SYNTHESIZE(int, district, District);
	// district name of the vehicle registration place
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// plate color code
	MYSQL_SYNTHESIZE(int, vehiclePlateColorCode, VehiclePlateColorCode);
	// vehicle type code
	MYSQL_SYNTHESIZE(string, vehicleType, VehicleType);
	// gross mass
	MYSQL_SYNTHESIZE(string, grossMass, GrossMass);
	// rated load mass
	MYSQL_SYNTHESIZE(string, vehicleTonnage, VehicleTonnage);
	// curb weight
	MYSQL_SYNTHESIZE(string, curbWeight, CurbWeight);
	// permitted traction mass
	MYSQL_SYNTHESIZE(string, tractionWeight, TractionWeight);
	// overall dimension
	MYSQL_SYNTHESIZE(string, gabarite, Gabarite);
	// owner of the vehicle
	MYSQL_SYNTHESIZE(string, owner, Owner);
	// owner type
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	// vehicle identification number
	MYSQL_SYNTHESIZE(string, vin, Vin);
	// driving license file number
	MYSQL_SYNTHESIZE(string, licenseNo, LicenseNo);
	// usage nature
	MYSQL_SYNTHESIZE(string, nature, Nature);
	// engine number
	MYSQL_SYNTHESIZE(string, engineNumber, EngineNumber);
	// vehicle registration certificate number
	MYSQL_SYNTHESIZE(string, vehicleRegistrationCertificateNo, VehicleRegistrationCertificateNo);
	// vehicle energy type
	MYSQL_SYNTHESIZE(string, vehicleEnergyType, VehicleEnergyType);
	// trailer id
	MYSQL_SYNTHESIZE(string, bracketId, BracketId);
	// driving license attachment
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	// issuing organization
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	// driving license register date
	MYSQL_SYNTHESIZE(string, registerDate, RegisterDate);
	// driving license issue date
	MYSQL_SYNTHESIZE(string, issueDate, IssueDate);
	// driving license expire date
	MYSQL_SYNTHESIZE(string, expireDate, ExpireDate);
	// driving license copy attachment
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	// road transport certificate number
	MYSQL_SYNTHESIZE(string, roadTransportCertificateNumber, RoadTransportCertificateNumber);
	// road transport certificate attachment
	MYSQL_SYNTHESIZE(string, roadTransportCertificateAttachment, RoadTransportCertificateAttachment);
	// road transport business license number
	MYSQL_SYNTHESIZE(string, roadTransportBusinessLicenseNumber, RoadTransportBusinessLicenseNumber);
	// road transport certificate expire date
	MYSQL_SYNTHESIZE(string, roadTransportCertificateExpireDate, RoadTransportCertificateExpireDate);
	// road transport certificate start date
	MYSQL_SYNTHESIZE(string, roadTransportCertificateStartDate, RoadTransportCertificateStartDate);
	// vehicle audit expire date
	MYSQL_SYNTHESIZE(string, vehicleAuditExpireDate, VehicleAuditExpireDate);
	// affiliated enterprise name
	MYSQL_SYNTHESIZE(string, relyEnterpriseName, RelyEnterpriseName);
	// affiliated enterprise agreement attachment
	MYSQL_SYNTHESIZE(string, relyEnterpriseAttachment, RelyEnterpriseAttachment);
	// affiliation expire date
	MYSQL_SYNTHESIZE(string, relyEnterpriseExpireDate, RelyEnterpriseExpireDate);
	// affiliated enterprise business license attachment
	MYSQL_SYNTHESIZE(string, relyEnterpriseBusinessLicenseAttachment, RelyEnterpriseBusinessLicenseAttachment);
	// affiliated enterprise unified social credit code
	MYSQL_SYNTHESIZE(string, relyEnterpriseUnifiedSocialCreditCode, RelyEnterpriseUnifiedSocialCreditCode);
	// affiliated enterprise road transport business license number
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseNumber, RelyEnterpriseRoadTransportBusinessLicenseNumber);
	// affiliated enterprise road transport business license attachment
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseAttachment, RelyEnterpriseRoadTransportBusinessLicenseAttachment);
	// affiliated enterprise road transport business license issue date
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseIssueDate, RelyEnterpriseRoadTransportBusinessLicenseIssueDate);
	// affiliated enterprise road transport business license expire date
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseExpireDate, RelyEnterpriseRoadTransportBusinessLicenseExpireDate);
	// manager id
	MYSQL_SYNTHESIZE(string, managerId, ManagerId);
	// brand model
	MYSQL_SYNTHESIZE(string, model, Model);
	// payee name
	MYSQL_SYNTHESIZE(string, receiveUserName, ReceiveUserName);
	// payee bank
	MYSQL_SYNTHESIZE(string, receiveBankName, ReceiveBankName);
	// payee bank account
	MYSQL_SYNTHESIZE(string, receiveBankNo, ReceiveBankNo);
	// remark
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// audit remark
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// audit status: 1 pending, 2 approved, 3 rejected
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// disabled flag: 0 enabled, 1 disabled
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// deleted flag: 0 normal, 1 deleted (soft delete)
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// create user id
	MYSQL_SYNTHESIZE(string, createUserId, CreateUserId);
	// create user name
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// create user type
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// create user type description
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// update user id
	MYSQL_SYNTHESIZE(string, updateUserId, UpdateUserId);
	// update user name
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	// update time
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// create time
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	VehicleDO() : BaseDO("t_vehicle")
	{
		MYSQL_ADD_FIELD_PK("vehicle_id", "s", vehicleId);
		MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD_NULLABLE("shorthand", "s", shorthand, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_number", "s", vehicleNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("province", "i", province, true);
		MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, true);
		MYSQL_ADD_FIELD_NULLABLE("city", "i", city, true);
		MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, true);
		MYSQL_ADD_FIELD_NULLABLE("district", "i", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_plate_color_code", "i", vehiclePlateColorCode, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_type", "s", vehicleType, true);
		MYSQL_ADD_FIELD_NULLABLE("gross_mass", "s", grossMass, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_tonnage", "s", vehicleTonnage, true);
		MYSQL_ADD_FIELD("curb_weight", "s", curbWeight);
		MYSQL_ADD_FIELD("traction_weight", "s", tractionWeight);
		MYSQL_ADD_FIELD_NULLABLE("gabarite", "s", gabarite, true);
		MYSQL_ADD_FIELD_NULLABLE("owner", "s", owner, true);
		MYSQL_ADD_FIELD_NULLABLE("owner_type", "i", ownerType, true);
		MYSQL_ADD_FIELD_NULLABLE("vin", "s", vin, true);
		MYSQL_ADD_FIELD_NULLABLE("license_no", "s", licenseNo, true);
		MYSQL_ADD_FIELD_NULLABLE("nature", "s", nature, true);
		MYSQL_ADD_FIELD_NULLABLE("engine_number", "s", engineNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_registration_certificate_no", "s", vehicleRegistrationCertificateNo, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_energy_type", "s", vehicleEnergyType, true);
		MYSQL_ADD_FIELD_NULLABLE("bracket_id", "s", bracketId, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_attachment", "s", drivingLicenseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("issuing_organizations", "s", issuingOrganizations, true);
		MYSQL_ADD_FIELD_NULLABLE("register_date", "s", registerDate, true);
		MYSQL_ADD_FIELD_NULLABLE("issue_date", "s", issueDate, true);
		MYSQL_ADD_FIELD_NULLABLE("expire_date", "s", expireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_number", "s", roadTransportCertificateNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_attachment", "s", roadTransportCertificateAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_business_license_number", "s", roadTransportBusinessLicenseNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_expire_date", "s", roadTransportCertificateExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("road_transport_certificate_start_date", "s", roadTransportCertificateStartDate, true);
		MYSQL_ADD_FIELD_NULLABLE("vehicle_audit_expire_date", "s", vehicleAuditExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_name", "s", relyEnterpriseName, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_attachment", "s", relyEnterpriseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_expire_date", "s", relyEnterpriseExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_business_license_attachment", "s", relyEnterpriseBusinessLicenseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_unified_social_credit_code", "s", relyEnterpriseUnifiedSocialCreditCode, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_number", "s", relyEnterpriseRoadTransportBusinessLicenseNumber, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_attachment", "s", relyEnterpriseRoadTransportBusinessLicenseAttachment, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_issue_date", "s", relyEnterpriseRoadTransportBusinessLicenseIssueDate, true);
		MYSQL_ADD_FIELD_NULLABLE("rely_enterprise_road_transport_business_license_expire_date", "s", relyEnterpriseRoadTransportBusinessLicenseExpireDate, true);
		MYSQL_ADD_FIELD_NULLABLE("manager_id", "s", managerId, true);
		MYSQL_ADD_FIELD_NULLABLE("model", "s", model, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_user_name", "s", receiveUserName, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_bank_name", "s", receiveBankName, true);
		MYSQL_ADD_FIELD_NULLABLE("receive_bank_no", "s", receiveBankNo, true);
		MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
		MYSQL_ADD_FIELD_NULLABLE("audit_remark", "s", auditRemark, true);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "s", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD_NULLABLE("update_user_id", "s", updateUserId, true);
		MYSQL_ADD_FIELD_NULLABLE("update_user_name", "s", updateUserName, true);
		MYSQL_ADD_FIELD("update_time", "s", updateTime);
		MYSQL_ADD_FIELD("create_time", "s", createTime);
	}
};

// Smart pointer alias of VehicleDO
typedef std::shared_ptr<VehicleDO> PtrVehicleDO;

#endif // !_VEHICLEDO_H_
