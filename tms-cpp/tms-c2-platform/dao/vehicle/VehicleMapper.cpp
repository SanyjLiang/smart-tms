#include "stdafx.h"
#include "VehicleMapper.h"

PtrVehicleDO VehicleMapper::mapper(ResultSet* resultSet) const
{
    auto data = std::make_shared<VehicleDO>();

    // 主键与所属企业。
    // 查询车辆时一定要把 enterprise_id 一起映射出来，Service 可以用它做隔离检查。
    data->setVehicleId(resultSet->getInt64("vehicle_id"));
    data->setEnterpriseId(resultSet->getInt64("enterprise_id"));

    // 基本信息。
    data->setBusinessMode(resultSet->getInt("business_mode"));
    data->setShorthand(resultSet->getString("shorthand").c_str());
    data->setVehicleNumber(resultSet->getString("vehicle_number").c_str());
    data->setProvince(resultSet->getUInt("province"));
    data->setProvinceName(resultSet->getString("province_name").c_str());
    data->setCity(resultSet->getUInt("city"));
    data->setCityName(resultSet->getString("city_name").c_str());
    data->setDistrict(resultSet->getUInt("district"));
    data->setDistrictName(resultSet->getString("district_name").c_str());

    // 行驶证中的车辆参数。
    data->setVehiclePlateColorCode(
        resultSet->getInt("vehicle_plate_color_code"));
    data->setVehicleType(resultSet->getString("vehicle_type").c_str());
    data->setGrossMass(static_cast<double>(resultSet->getDouble("gross_mass")));
    data->setVehicleTonnage(
        static_cast<double>(resultSet->getDouble("vehicle_tonnage")));
    data->setCurbWeight(
        static_cast<double>(resultSet->getDouble("curb_weight")));
    data->setTractionWeight(
        static_cast<double>(resultSet->getDouble("traction_weight")));
    data->setGabarite(resultSet->getString("gabarite").c_str());
    data->setOwner(resultSet->getString("owner").c_str());
    data->setOwnerType(resultSet->getInt("owner_type"));
    data->setVin(resultSet->getString("vin").c_str());
    data->setLicenseNo(resultSet->getString("license_no").c_str());
    data->setNature(resultSet->getString("nature").c_str());
    data->setEngineNumber(resultSet->getString("engine_number").c_str());
    data->setRegistrationCertificateNo(
        resultSet->getString("vehicle_registration_certificate_no").c_str());
    data->setVehicleEnergyType(
        resultSet->getString("vehicle_energy_type").c_str());

    // 挂车和行驶证信息。
    // 附件列在数据库里保存文件 ID 的字符串，这里不把它转换成业务 URL。
    data->setBracketId(resultSet->getInt64("bracket_id"));
    data->setDrivingLicenseAttachment(
        resultSet->getString("driving_license_attachment").c_str());
    data->setIssuingOrganizations(
        resultSet->getString("issuing_organizations").c_str());
    data->setRegisterDate(resultSet->getString("register_date").c_str());
    data->setIssueDate(resultSet->getString("issue_date").c_str());
    data->setExpireDate(resultSet->getString("expire_date").c_str());
    data->setDrivingLicenseEctypeAttachment(
        resultSet->getString("driving_license_ectype_attachment").c_str());

    // 道路运输证信息。
    data->setRoadTransportCertificateNumber(
        resultSet->getString("road_transport_certificate_number").c_str());
    data->setRoadTransportCertificateAttachment(
        resultSet->getString("road_transport_certificate_attachment").c_str());
    data->setRoadTransportBusinessLicenseNumber(
        resultSet->getString("road_transport_business_license_number").c_str());
    data->setRoadTransportCertificateExpireDate(
        resultSet->getString("road_transport_certificate_expire_date").c_str());
    data->setRoadTransportCertificateStartDate(
        resultSet->getString("road_transport_certificate_start_date").c_str());
    data->setVehicleAuditExpireDate(
        resultSet->getString("vehicle_audit_expire_date").c_str());

    // 挂靠企业信息。
    data->setRelyEnterpriseName(
        resultSet->getString("rely_enterprise_name").c_str());
    data->setRelyEnterpriseAttachment(
        resultSet->getString("rely_enterprise_attachment").c_str());
    data->setRelyEnterpriseExpireDate(
        resultSet->getString("rely_enterprise_expire_date").c_str());
    data->setRelyEnterpriseBusinessLicenseAttachment(
        resultSet->getString("rely_enterprise_business_license_attachment").c_str());
    data->setRelyEnterpriseUnifiedSocialCreditCode(
        resultSet->getString("rely_enterprise_unified_social_credit_code").c_str());
    data->setRelyEnterpriseRoadTransportBusinessLicenseNumber(
        resultSet->getString(
            "rely_enterprise_road_transport_business_license_number").c_str());
    data->setRelyEnterpriseRoadTransportBusinessLicenseAttachment(
        resultSet->getString(
            "rely_enterprise_road_transport_business_license_attachment").c_str());
    data->setRelyEnterpriseRoadTransportBusinessLicenseIssueDate(
        resultSet->getString(
            "rely_enterprise_road_transport_business_license_issue_date").c_str());
    data->setRelyEnterpriseRoadTransportBusinessLicenseExpireDate(
        resultSet->getString(
            "rely_enterprise_road_transport_business_license_expire_date").c_str());

    // 负责人、品牌型号和车主收款信息。
    data->setManagerId(resultSet->getInt64("manager_id"));
    data->setModel(resultSet->getString("model").c_str());
    data->setReceiveUserName(
        resultSet->getString("receive_user_name").c_str());
    data->setReceiveBankName(
        resultSet->getString("receive_bank_name").c_str());
    data->setReceiveBankNo(resultSet->getString("receive_bank_no").c_str());
    data->setRemark(resultSet->getString("remark").c_str());

    // 审核、禁用、软删除和审计字段。
    // Mapper 可以读出来，但 updateVehicle 不允许把它们写回数据库。
    data->setAuditRemark(resultSet->getString("audit_remark").c_str());
    data->setAuditStatus(resultSet->getInt("audit_status"));
    data->setDisabledFlag(resultSet->getInt("disabled_flag"));
    data->setDeletedFlag(resultSet->getInt("deleted_flag"));
    data->setCreateUserId(resultSet->getInt64("create_user_id"));
    data->setCreateUserName(resultSet->getString("create_user_name").c_str());
    data->setCreateUserType(resultSet->getInt("create_user_type"));
    data->setCreateUserTypeDesc(
        resultSet->getString("create_user_type_desc").c_str());
    data->setUpdateUserId(resultSet->getInt64("update_user_id"));
    data->setUpdateUserName(resultSet->getString("update_user_name").c_str());
    data->setUpdateTime(resultSet->getString("update_time").c_str());
    data->setCreateTime(resultSet->getString("create_time").c_str());

    return data;
}
