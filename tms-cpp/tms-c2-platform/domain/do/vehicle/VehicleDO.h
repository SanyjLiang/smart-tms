#pragma once

#include "../DoInclude.h"

// 对应数据库表 t_vehicle
// 承载车辆修改和业务查询所需的全部主表字段
class VehicleDO : public BaseDO
{
    // 主键与企业隔离
    MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);

    // 基本信息和车籍地
    MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
    MYSQL_SYNTHESIZE(std::string, shorthand, Shorthand);
    MYSQL_SYNTHESIZE(std::string, vehicleNumber, VehicleNumber);
    MYSQL_SYNTHESIZE(uint32_t, province, Province);
    MYSQL_SYNTHESIZE(std::string, provinceName, ProvinceName);
    MYSQL_SYNTHESIZE(uint32_t, city, City);
    MYSQL_SYNTHESIZE(std::string, cityName, CityName);
    MYSQL_SYNTHESIZE(uint32_t, district, District);
    MYSQL_SYNTHESIZE(std::string, districtName, DistrictName);

    // 行驶证中的车辆参数
    MYSQL_SYNTHESIZE(int, vehiclePlateColorCode, VehiclePlateColorCode);
    MYSQL_SYNTHESIZE(std::string, vehicleType, VehicleType);
    MYSQL_SYNTHESIZE(double, grossMass, GrossMass);
    MYSQL_SYNTHESIZE(double, vehicleTonnage, VehicleTonnage);
    MYSQL_SYNTHESIZE(double, curbWeight, CurbWeight);
    MYSQL_SYNTHESIZE(double, tractionWeight, TractionWeight);
    MYSQL_SYNTHESIZE(std::string, gabarite, Gabarite);
    MYSQL_SYNTHESIZE(std::string, owner, Owner);
    MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
    MYSQL_SYNTHESIZE(std::string, vin, Vin);
    MYSQL_SYNTHESIZE(std::string, licenseNo, LicenseNo);
    MYSQL_SYNTHESIZE(std::string, nature, Nature);
    MYSQL_SYNTHESIZE(std::string, engineNumber, EngineNumber);
    MYSQL_SYNTHESIZE(
        std::string,
        registrationCertificateNo,
        RegistrationCertificateNo);
    MYSQL_SYNTHESIZE(std::string, vehicleEnergyType, VehicleEnergyType);

    // 挂车和行驶证附件
    MYSQL_SYNTHESIZE(int64_t, bracketId, BracketId);
    MYSQL_SYNTHESIZE(
        std::string,
        drivingLicenseAttachment,
        DrivingLicenseAttachment);
    MYSQL_SYNTHESIZE(
        std::string,
        issuingOrganizations,
        IssuingOrganizations);
    MYSQL_SYNTHESIZE(std::string, registerDate, RegisterDate);
    MYSQL_SYNTHESIZE(std::string, issueDate, IssueDate);
    MYSQL_SYNTHESIZE(std::string, expireDate, ExpireDate);
    MYSQL_SYNTHESIZE(
        std::string,
        drivingLicenseEctypeAttachment,
        DrivingLicenseEctypeAttachment);

    // 道路运输证信息
    MYSQL_SYNTHESIZE(
        std::string,
        roadTransportCertificateNumber,
        RoadTransportCertificateNumber);
    MYSQL_SYNTHESIZE(
        std::string,
        roadTransportCertificateAttachment,
        RoadTransportCertificateAttachment);
    MYSQL_SYNTHESIZE(
        std::string,
        roadTransportBusinessLicenseNumber,
        RoadTransportBusinessLicenseNumber);
    MYSQL_SYNTHESIZE(
        std::string,
        roadTransportCertificateExpireDate,
        RoadTransportCertificateExpireDate);
    MYSQL_SYNTHESIZE(
        std::string,
        roadTransportCertificateStartDate,
        RoadTransportCertificateStartDate);
    MYSQL_SYNTHESIZE(
        std::string,
        vehicleAuditExpireDate,
        VehicleAuditExpireDate);

    // 挂靠企业信息
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseName,
        RelyEnterpriseName);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseAttachment,
        RelyEnterpriseAttachment);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseExpireDate,
        RelyEnterpriseExpireDate);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseBusinessLicenseAttachment,
        RelyEnterpriseBusinessLicenseAttachment);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseUnifiedSocialCreditCode,
        RelyEnterpriseUnifiedSocialCreditCode);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseRoadTransportBusinessLicenseNumber,
        RelyEnterpriseRoadTransportBusinessLicenseNumber);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseRoadTransportBusinessLicenseAttachment,
        RelyEnterpriseRoadTransportBusinessLicenseAttachment);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseRoadTransportBusinessLicenseIssueDate,
        RelyEnterpriseRoadTransportBusinessLicenseIssueDate);
    MYSQL_SYNTHESIZE(
        std::string,
        relyEnterpriseRoadTransportBusinessLicenseExpireDate,
        RelyEnterpriseRoadTransportBusinessLicenseExpireDate);

    // 负责人、品牌型号和车主收款信息
    MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
    MYSQL_SYNTHESIZE(std::string, model, Model);
    MYSQL_SYNTHESIZE(std::string, receiveUserName, ReceiveUserName);
    MYSQL_SYNTHESIZE(std::string, receiveBankName, ReceiveBankName);
    MYSQL_SYNTHESIZE(std::string, receiveBankNo, ReceiveBankNo);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);

    // 审核、禁用和软删除状态
    MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);

    // 创建和更新审计字段
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(
        std::string,
        createUserTypeDesc,
        CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
    MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    VehicleDO() : BaseDO("t_vehicle")
    {
        // 主键与企业隔离
        MYSQL_ADD_FIELD_PK("vehicle_id", "ll", vehicleId);
        MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);

        // 基本信息和车籍地
        MYSQL_ADD_FIELD("business_mode", "i", businessMode);
        MYSQL_ADD_FIELD_NULLABLE("shorthand", "s", shorthand, true);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_number", "s", vehicleNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("province", "ui", province, true);
        MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, true);
        MYSQL_ADD_FIELD_NULLABLE("city", "ui", city, true);
        MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, true);
        MYSQL_ADD_FIELD_NULLABLE("district", "ui", district, true);
        MYSQL_ADD_FIELD_NULLABLE(
            "district_name",
            "s",
            districtName,
            true);

        // 行驶证中的车辆参数
        MYSQL_ADD_FIELD_NULLABLE(
            "vehicle_plate_color_code",
            "i",
            vehiclePlateColorCode,
            true);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_type", "s", vehicleType, true);
        MYSQL_ADD_FIELD_NULLABLE("gross_mass", "d", grossMass, true);
        MYSQL_ADD_FIELD_NULLABLE(
            "vehicle_tonnage",
            "d",
            vehicleTonnage,
            true);
        MYSQL_ADD_FIELD("curb_weight", "d", curbWeight);
        MYSQL_ADD_FIELD("traction_weight", "d", tractionWeight);
        MYSQL_ADD_FIELD_NULLABLE("gabarite", "s", gabarite, true);
        MYSQL_ADD_FIELD_NULLABLE("owner", "s", owner, true);
        MYSQL_ADD_FIELD_NULLABLE("owner_type", "i", ownerType, true);
        MYSQL_ADD_FIELD_NULLABLE("vin", "s", vin, true);
        MYSQL_ADD_FIELD_NULLABLE("license_no", "s", licenseNo, true);
        MYSQL_ADD_FIELD_NULLABLE("nature", "s", nature, true);
        MYSQL_ADD_FIELD_NULLABLE(
            "engine_number",
            "s",
            engineNumber,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "vehicle_registration_certificate_no",
            "s",
            registrationCertificateNo,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "vehicle_energy_type",
            "s",
            vehicleEnergyType,
            true);

        // 挂车和行驶证附件
        MYSQL_ADD_FIELD_NULLABLE("bracket_id", "ll", bracketId, true);
        MYSQL_ADD_FIELD_NULLABLE(
            "driving_license_attachment",
            "s",
            drivingLicenseAttachment,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "issuing_organizations",
            "s",
            issuingOrganizations,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "register_date",
            "dt",
            registerDate,
            true);
        MYSQL_ADD_FIELD_NULLABLE("issue_date", "dt", issueDate, true);
        MYSQL_ADD_FIELD_NULLABLE("expire_date", "dt", expireDate, true);
        MYSQL_ADD_FIELD_NULLABLE(
            "driving_license_ectype_attachment",
            "s",
            drivingLicenseEctypeAttachment,
            true);

        // 道路运输证信息
        MYSQL_ADD_FIELD_NULLABLE(
            "road_transport_certificate_number",
            "s",
            roadTransportCertificateNumber,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "road_transport_certificate_attachment",
            "s",
            roadTransportCertificateAttachment,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "road_transport_business_license_number",
            "s",
            roadTransportBusinessLicenseNumber,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "road_transport_certificate_expire_date",
            "dt",
            roadTransportCertificateExpireDate,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "road_transport_certificate_start_date",
            "dt",
            roadTransportCertificateStartDate,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "vehicle_audit_expire_date",
            "dt",
            vehicleAuditExpireDate,
            true);

        // 挂靠企业信息
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_name",
            "s",
            relyEnterpriseName,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_attachment",
            "s",
            relyEnterpriseAttachment,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_expire_date",
            "dt",
            relyEnterpriseExpireDate,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_business_license_attachment",
            "s",
            relyEnterpriseBusinessLicenseAttachment,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_unified_social_credit_code",
            "s",
            relyEnterpriseUnifiedSocialCreditCode,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_road_transport_business_license_number",
            "s",
            relyEnterpriseRoadTransportBusinessLicenseNumber,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_road_transport_business_license_attachment",
            "s",
            relyEnterpriseRoadTransportBusinessLicenseAttachment,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_road_transport_business_license_issue_date",
            "dt",
            relyEnterpriseRoadTransportBusinessLicenseIssueDate,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "rely_enterprise_road_transport_business_license_expire_date",
            "dt",
            relyEnterpriseRoadTransportBusinessLicenseExpireDate,
            true);

        // 负责人、品牌型号和车主收款信息
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ll", managerId, true);
        MYSQL_ADD_FIELD_NULLABLE("model", "s", model, true);
        MYSQL_ADD_FIELD_NULLABLE(
            "receive_user_name",
            "s",
            receiveUserName,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "receive_bank_name",
            "s",
            receiveBankName,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "receive_bank_no",
            "s",
            receiveBankNo,
            true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);

        // 审核、禁用和软删除状态
        MYSQL_ADD_FIELD_NULLABLE(
            "audit_remark",
            "s",
            auditRemark,
            true);
        MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
        MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
        MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);

        // 创建和更新审计字段
        MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
        MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
        MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
        MYSQL_ADD_FIELD(
            "create_user_type_desc",
            "s",
            createUserTypeDesc);
        MYSQL_ADD_FIELD_NULLABLE(
            "update_user_id",
            "ll",
            updateUserId,
            true);
        MYSQL_ADD_FIELD_NULLABLE(
            "update_user_name",
            "s",
            updateUserName,
            true);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<VehicleDO> PtrVehicleDO;
