#pragma once
#ifndef _VEHICLE_DO_
#define _VEHICLE_DO_

#include "../DoInclude.h"
#include <cstdint>

class VehicleDO : public BaseDO
{
	MYSQL_SYNTHESIZE(std::int64_t, vehicleId, VehicleId);
	MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	MYSQL_SYNTHESIZE(string, shorthand, Shorthand);
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	MYSQL_SYNTHESIZE(int, province, Province);
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	MYSQL_SYNTHESIZE(int, city, City);
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	MYSQL_SYNTHESIZE(int, district, District);
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	MYSQL_SYNTHESIZE(int, vehiclePlateColorCode, VehiclePlateColorCode);
	MYSQL_SYNTHESIZE(string, vehicleType, VehicleType);
	MYSQL_SYNTHESIZE(double, grossMass, GrossMass);
	MYSQL_SYNTHESIZE(double, vehicleTonnage, VehicleTonnage);
	MYSQL_SYNTHESIZE(double, curbWeight, CurbWeight);
	MYSQL_SYNTHESIZE(double, tractionWeight, TractionWeight);
	MYSQL_SYNTHESIZE(string, gabarite, Gabarite);
	MYSQL_SYNTHESIZE(string, owner, Owner);
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	MYSQL_SYNTHESIZE(string, vin, Vin);
	MYSQL_SYNTHESIZE(string, licenseNo, LicenseNo);
	MYSQL_SYNTHESIZE(string, nature, Nature);
	MYSQL_SYNTHESIZE(string, engineNumber, EngineNumber);
	MYSQL_SYNTHESIZE(string, vehicleRegistrationCertificateNo, VehicleRegistrationCertificateNo);
	MYSQL_SYNTHESIZE(string, vehicleEnergyType, VehicleEnergyType);
	MYSQL_SYNTHESIZE(std::int64_t, bracketId, BracketId);
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	MYSQL_SYNTHESIZE(string, registerDate, RegisterDate);
	MYSQL_SYNTHESIZE(string, issueDate, IssueDate);
	MYSQL_SYNTHESIZE(string, expireDate, ExpireDate);
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	MYSQL_SYNTHESIZE(string, roadTransportCertificateNumber, RoadTransportCertificateNumber);
	MYSQL_SYNTHESIZE(string, roadTransportCertificateAttachment, RoadTransportCertificateAttachment);
	MYSQL_SYNTHESIZE(string, roadTransportBusinessLicenseNumber, RoadTransportBusinessLicenseNumber);
	MYSQL_SYNTHESIZE(string, roadTransportCertificateExpireDate, RoadTransportCertificateExpireDate);
	MYSQL_SYNTHESIZE(string, roadTransportCertificateStartDate, RoadTransportCertificateStartDate);
	MYSQL_SYNTHESIZE(string, vehicleAuditExpireDate, VehicleAuditExpireDate);
	MYSQL_SYNTHESIZE(string, relyEnterpriseName, RelyEnterpriseName);
	MYSQL_SYNTHESIZE(string, relyEnterpriseAttachment, RelyEnterpriseAttachment);
	MYSQL_SYNTHESIZE(string, relyEnterpriseExpireDate, RelyEnterpriseExpireDate);
	MYSQL_SYNTHESIZE(string, relyEnterpriseBusinessLicenseAttachment, RelyEnterpriseBusinessLicenseAttachment);
	MYSQL_SYNTHESIZE(string, relyEnterpriseUnifiedSocialCreditCode, RelyEnterpriseUnifiedSocialCreditCode);
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseNumber, RelyEnterpriseRoadTransportBusinessLicenseNumber);
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseAttachment, RelyEnterpriseRoadTransportBusinessLicenseAttachment);
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseIssueDate, RelyEnterpriseRoadTransportBusinessLicenseIssueDate);
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseExpireDate, RelyEnterpriseRoadTransportBusinessLicenseExpireDate);
	MYSQL_SYNTHESIZE(std::int64_t, managerId, ManagerId);
	MYSQL_SYNTHESIZE(string, model, Model);
	MYSQL_SYNTHESIZE(string, receiveUserName, ReceiveUserName);
	MYSQL_SYNTHESIZE(string, receiveBankName, ReceiveBankName);
	MYSQL_SYNTHESIZE(string, receiveBankNo, ReceiveBankNo);
	MYSQL_SYNTHESIZE(string, remark, Remark);
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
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
	VehicleDO() : BaseDO("t_vehicle")
	{
		MYSQL_ADD_FIELD_PK("vehicle_id", "ll", vehicleId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("shorthand", "s", shorthand);
		MYSQL_ADD_FIELD("vehicle_number", "s", vehicleNumber);
		MYSQL_ADD_FIELD("province", "i", province);
		MYSQL_ADD_FIELD("province_name", "s", provinceName);
		MYSQL_ADD_FIELD("city", "i", city);
		MYSQL_ADD_FIELD("city_name", "s", cityName);
		MYSQL_ADD_FIELD("district", "i", district);
		MYSQL_ADD_FIELD("district_name", "s", districtName);
		MYSQL_ADD_FIELD("vehicle_plate_color_code", "i", vehiclePlateColorCode);
		MYSQL_ADD_FIELD("vehicle_type", "s", vehicleType);
		MYSQL_ADD_FIELD("gross_mass", "d", grossMass);
		MYSQL_ADD_FIELD("vehicle_tonnage", "d", vehicleTonnage);
		MYSQL_ADD_FIELD("curb_weight", "d", curbWeight);
		MYSQL_ADD_FIELD("traction_weight", "d", tractionWeight);
		MYSQL_ADD_FIELD("gabarite", "s", gabarite);
		MYSQL_ADD_FIELD("owner", "s", owner);
		MYSQL_ADD_FIELD("owner_type", "i", ownerType);
		MYSQL_ADD_FIELD("vin", "s", vin);
		MYSQL_ADD_FIELD("license_no", "s", licenseNo);
		MYSQL_ADD_FIELD("nature", "s", nature);
		MYSQL_ADD_FIELD("engine_number", "s", engineNumber);
		MYSQL_ADD_FIELD("vehicle_registration_certificate_no", "s", vehicleRegistrationCertificateNo);
		MYSQL_ADD_FIELD("vehicle_energy_type", "s", vehicleEnergyType);
		MYSQL_ADD_FIELD("bracket_id", "ll", bracketId);
		MYSQL_ADD_FIELD("driving_license_attachment", "s", drivingLicenseAttachment);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
		MYSQL_ADD_FIELD("register_date", "s", registerDate);
		MYSQL_ADD_FIELD("issue_date", "s", issueDate);
		MYSQL_ADD_FIELD("expire_date", "s", expireDate);
		MYSQL_ADD_FIELD("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment);
		MYSQL_ADD_FIELD("road_transport_certificate_number", "s", roadTransportCertificateNumber);
		MYSQL_ADD_FIELD("road_transport_certificate_attachment", "s", roadTransportCertificateAttachment);
		MYSQL_ADD_FIELD("road_transport_business_license_number", "s", roadTransportBusinessLicenseNumber);
		MYSQL_ADD_FIELD("road_transport_certificate_expire_date", "s", roadTransportCertificateExpireDate);
		MYSQL_ADD_FIELD("road_transport_certificate_start_date", "s", roadTransportCertificateStartDate);
		MYSQL_ADD_FIELD("vehicle_audit_expire_date", "s", vehicleAuditExpireDate);
		MYSQL_ADD_FIELD("rely_enterprise_name", "s", relyEnterpriseName);
		MYSQL_ADD_FIELD("rely_enterprise_attachment", "s", relyEnterpriseAttachment);
		MYSQL_ADD_FIELD("rely_enterprise_expire_date", "s", relyEnterpriseExpireDate);
		MYSQL_ADD_FIELD("rely_enterprise_business_license_attachment", "s", relyEnterpriseBusinessLicenseAttachment);
		MYSQL_ADD_FIELD("rely_enterprise_unified_social_credit_code", "s", relyEnterpriseUnifiedSocialCreditCode);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_number", "s", relyEnterpriseRoadTransportBusinessLicenseNumber);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_attachment", "s", relyEnterpriseRoadTransportBusinessLicenseAttachment);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_issue_date", "s", relyEnterpriseRoadTransportBusinessLicenseIssueDate);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_expire_date", "s", relyEnterpriseRoadTransportBusinessLicenseExpireDate);
		MYSQL_ADD_FIELD("manager_id", "ll", managerId);
		MYSQL_ADD_FIELD("model", "s", model);
		MYSQL_ADD_FIELD("receive_user_name", "s", receiveUserName);
		MYSQL_ADD_FIELD("receive_bank_name", "s", receiveBankName);
		MYSQL_ADD_FIELD("receive_bank_no", "s", receiveBankNo);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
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

typedef std::shared_ptr<VehicleDO> PtrVehicleDO;

#endif