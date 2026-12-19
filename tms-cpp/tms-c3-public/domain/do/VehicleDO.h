#pragma once
#ifndef _VEHICLE_DO_H_
#define _VEHICLE_DO_H_
#include "DoInclude.h"

#include <cstdint>
/**
 * 车辆表数据库实体
 */
class VehicleDO : public BaseDO
{
	// 车辆主键ID
	MYSQL_SYNTHESIZE(uint64_t, vehicleId, VehicleId);
	// 企业ID
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 经营方式
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// 速记码
	MYSQL_SYNTHESIZE(string, shorthand, Shorthand);
	// 车牌号
	MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
	// 省份编码
	MYSQL_SYNTHESIZE(uint32_t, province, Province);
	// 省份名称
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// 城市编码
	MYSQL_SYNTHESIZE(uint32_t, city, City);
	// 城市名称
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// 区县编码
	MYSQL_SYNTHESIZE(uint32_t, district, District);
	// 区县名称
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// 车牌颜色代码
	MYSQL_SYNTHESIZE(int, vehiclePlateColorCode, VehiclePlateColorCode);
	// 车辆类型代码
	MYSQL_SYNTHESIZE(string, vehicleType, VehicleType);
	// 总质量
	MYSQL_SYNTHESIZE(string, grossMass, GrossMass);
	// 核定载质量
	MYSQL_SYNTHESIZE(string, vehicleTonnage, VehicleTonnage);
	// 整备质量
	MYSQL_SYNTHESIZE(string, curbWeight, CurbWeight);
	// 准牵引质量
	MYSQL_SYNTHESIZE(string, tractionWeight, TractionWeight);
	// 外廓尺寸
	MYSQL_SYNTHESIZE(string, gabarite, Gabarite);
	// 车辆所属人
	MYSQL_SYNTHESIZE(string, owner, Owner);
	// 所属人性质
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	// 车辆识别代码VIN
	MYSQL_SYNTHESIZE(string, vin, Vin);
	// 行驶证档案编号
	MYSQL_SYNTHESIZE(string, licenseNo, LicenseNo);
	// 使用性质
	MYSQL_SYNTHESIZE(string, nature, Nature);
	// 发动机号
	MYSQL_SYNTHESIZE(string, engineNumber, EngineNumber);
	// 机动车登记证书编号
	MYSQL_SYNTHESIZE(string, vehicleRegistrationCertificateNo, VehicleRegistrationCertificateNo);
	// 车辆能源类型
	MYSQL_SYNTHESIZE(string, vehicleEnergyType, VehicleEnergyType);
	// 托架车ID
	MYSQL_SYNTHESIZE(uint64_t, bracketId, BracketId);
	// 行驶证附件
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	// 发证机关
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	// 行驶证注册日期
	MYSQL_SYNTHESIZE(string, registerDate, RegisterDate);
	// 行驶证发证日期
	MYSQL_SYNTHESIZE(string, issueDate, IssueDate);
	// 行驶证到期日期
	MYSQL_SYNTHESIZE(string, expireDate, ExpireDate);
	// 行驶证副本附件
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	// 道路运输证号
	MYSQL_SYNTHESIZE(string, roadTransportCertificateNumber, RoadTransportCertificateNumber);
	// 道路运输证附件
	MYSQL_SYNTHESIZE(string, roadTransportCertificateAttachment, RoadTransportCertificateAttachment);
	// 道路运输经营许可证号
	MYSQL_SYNTHESIZE(string, roadTransportBusinessLicenseNumber, RoadTransportBusinessLicenseNumber);
	// 道路运输证到期时间
	MYSQL_SYNTHESIZE(string, roadTransportCertificateExpireDate, RoadTransportCertificateExpireDate);
	// 道路运输证有效期开始日期
	MYSQL_SYNTHESIZE(string, roadTransportCertificateStartDate, RoadTransportCertificateStartDate);
	// 车辆审验到期时间
	MYSQL_SYNTHESIZE(string, vehicleAuditExpireDate, VehicleAuditExpireDate);
	// 挂靠企业名称
	MYSQL_SYNTHESIZE(string, relyEnterpriseName, RelyEnterpriseName);
	// 挂靠企业协议附件
	MYSQL_SYNTHESIZE(string, relyEnterpriseAttachment, RelyEnterpriseAttachment);
	// 挂靠到期时间
	MYSQL_SYNTHESIZE(string, relyEnterpriseExpireDate, RelyEnterpriseExpireDate);
	// 挂靠企业营业执照附件
	MYSQL_SYNTHESIZE(string, relyEnterpriseBusinessLicenseAttachment, RelyEnterpriseBusinessLicenseAttachment);
	// 挂靠企业统一社会信用代码
	MYSQL_SYNTHESIZE(string, relyEnterpriseUnifiedSocialCreditCode, RelyEnterpriseUnifiedSocialCreditCode);
	// 挂靠企业道路运输经营许可证号
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseNumber, RelyEnterpriseRoadTransportBusinessLicenseNumber);
	// 挂靠企业道路运输经营许可证附件
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseAttachment, RelyEnterpriseRoadTransportBusinessLicenseAttachment);
	// 挂靠企业道路运输经营许可证发证日期
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseIssueDate, RelyEnterpriseRoadTransportBusinessLicenseIssueDate);
	// 挂靠企业道路运输经营许可证结束日期
	MYSQL_SYNTHESIZE(string, relyEnterpriseRoadTransportBusinessLicenseExpireDate, RelyEnterpriseRoadTransportBusinessLicenseExpireDate);
	// 负责人ID
	MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
	// 品牌型号
	MYSQL_SYNTHESIZE(string, model, Model);
	// 收款人姓名
	MYSQL_SYNTHESIZE(string, receiveUserName, ReceiveUserName);
	// 收款人银行
	MYSQL_SYNTHESIZE(string, receiveBankName, ReceiveBankName);
	// 收款人银行账号
	MYSQL_SYNTHESIZE(string, receiveBankNo, ReceiveBankNo);
	// 备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 审核备注
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// 审核状态
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// 禁用状态
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// 删除标识
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// 创建人ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人名称
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 创建人类型
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// 创建人类型描述
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// 更新人ID
	MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);
	// 更新人名称
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	VehicleDO() : BaseDO("t_vehicle")
	{
		MYSQL_ADD_FIELD_PK("vehicle_id", "ull", vehicleId);
		MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("shorthand", "s", shorthand);
		MYSQL_ADD_FIELD("vehicle_number", "s", vehicleNumber);
		MYSQL_ADD_FIELD("province", "ui", province);
		MYSQL_ADD_FIELD("province_name", "s", provinceName);
		MYSQL_ADD_FIELD("city", "ui", city);
		MYSQL_ADD_FIELD("city_name", "s", cityName);
		MYSQL_ADD_FIELD("district", "ui", district);
		MYSQL_ADD_FIELD("district_name", "s", districtName);
		MYSQL_ADD_FIELD("vehicle_plate_color_code", "i", vehiclePlateColorCode);
		MYSQL_ADD_FIELD("vehicle_type", "s", vehicleType);
		MYSQL_ADD_FIELD("gross_mass", "s", grossMass);
		MYSQL_ADD_FIELD("vehicle_tonnage", "s", vehicleTonnage);
		MYSQL_ADD_FIELD("curb_weight", "s", curbWeight);
		MYSQL_ADD_FIELD("traction_weight", "s", tractionWeight);
		MYSQL_ADD_FIELD("gabarite", "s", gabarite);
		MYSQL_ADD_FIELD("owner", "s", owner);
		MYSQL_ADD_FIELD("owner_type", "i", ownerType);
		MYSQL_ADD_FIELD("vin", "s", vin);
		MYSQL_ADD_FIELD("license_no", "s", licenseNo);
		MYSQL_ADD_FIELD("nature", "s", nature);
		MYSQL_ADD_FIELD("engine_number", "s", engineNumber);
		MYSQL_ADD_FIELD("vehicle_registration_certificate_no", "s", vehicleRegistrationCertificateNo);
		MYSQL_ADD_FIELD("vehicle_energy_type", "s", vehicleEnergyType);
		MYSQL_ADD_FIELD("bracket_id", "ull", bracketId);
		MYSQL_ADD_FIELD("driving_license_attachment", "s", drivingLicenseAttachment);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
		MYSQL_ADD_FIELD("register_date", "dt", registerDate);
		MYSQL_ADD_FIELD("issue_date", "dt", issueDate);
		MYSQL_ADD_FIELD("expire_date", "dt", expireDate);
		MYSQL_ADD_FIELD("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment);
		MYSQL_ADD_FIELD("road_transport_certificate_number", "s", roadTransportCertificateNumber);
		MYSQL_ADD_FIELD("road_transport_certificate_attachment", "s", roadTransportCertificateAttachment);
		MYSQL_ADD_FIELD("road_transport_business_license_number", "s", roadTransportBusinessLicenseNumber);
		MYSQL_ADD_FIELD("road_transport_certificate_expire_date", "dt", roadTransportCertificateExpireDate);
		MYSQL_ADD_FIELD("road_transport_certificate_start_date", "dt", roadTransportCertificateStartDate);
		MYSQL_ADD_FIELD("vehicle_audit_expire_date", "dt", vehicleAuditExpireDate);
		MYSQL_ADD_FIELD("rely_enterprise_name", "s", relyEnterpriseName);
		MYSQL_ADD_FIELD("rely_enterprise_attachment", "s", relyEnterpriseAttachment);
		MYSQL_ADD_FIELD("rely_enterprise_expire_date", "dt", relyEnterpriseExpireDate);
		MYSQL_ADD_FIELD("rely_enterprise_business_license_attachment", "s", relyEnterpriseBusinessLicenseAttachment);
		MYSQL_ADD_FIELD("rely_enterprise_unified_social_credit_code", "s", relyEnterpriseUnifiedSocialCreditCode);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_number", "s", relyEnterpriseRoadTransportBusinessLicenseNumber);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_attachment", "s", relyEnterpriseRoadTransportBusinessLicenseAttachment);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_issue_date", "dt", relyEnterpriseRoadTransportBusinessLicenseIssueDate);
		MYSQL_ADD_FIELD("rely_enterprise_road_transport_business_license_expire_date", "dt", relyEnterpriseRoadTransportBusinessLicenseExpireDate);
		MYSQL_ADD_FIELD("manager_id", "ull", managerId);
		MYSQL_ADD_FIELD("model", "s", model);
		MYSQL_ADD_FIELD("receive_user_name", "s", receiveUserName);
		MYSQL_ADD_FIELD("receive_bank_name", "s", receiveBankName);
		MYSQL_ADD_FIELD("receive_bank_no", "s", receiveBankNo);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("update_user_id", "ull", updateUserId);
		MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}

	// 带参构造，委托无参构造，和你给的 MenuDO 模板一致
	VehicleDO(uint64_t vehicleId, uint64_t enterpriseId, int businessMode, string shorthand, string vehicleNumber,
		int province, string provinceName, int city, string cityName, int district, string districtName,
		int vehiclePlateColorCode, string vehicleType, string grossMass, string vehicleTonnage, string curbWeight,
		string tractionWeight, string gabarite, string owner, int ownerType, string vin, string licenseNo,
		string nature, string engineNumber, string vehicleRegistrationCertificateNo, string vehicleEnergyType,
		uint64_t bracketId, string drivingLicenseAttachment, string issuingOrganizations, string registerDate,
		string issueDate, string expireDate, string drivingLicenseEctypeAttachment, string roadTransportCertificateNumber,
		string roadTransportCertificateAttachment, string roadTransportBusinessLicenseNumber,
		string roadTransportCertificateExpireDate, string roadTransportCertificateStartDate, string vehicleAuditExpireDate,
		string relyEnterpriseName, string relyEnterpriseAttachment, string relyEnterpriseExpireDate,
		string relyEnterpriseBusinessLicenseAttachment, string relyEnterpriseUnifiedSocialCreditCode,
		string relyEnterpriseRoadTransportBusinessLicenseNumber, string relyEnterpriseRoadTransportBusinessLicenseAttachment,
		string relyEnterpriseRoadTransportBusinessLicenseIssueDate, string relyEnterpriseRoadTransportBusinessLicenseExpireDate,
		uint64_t managerId, string model, string receiveUserName, string receiveBankName, string receiveBankNo,
		string remark, string auditRemark, int auditStatus, int disabledFlag, int deletedFlag,
		uint64_t createUserId, string createUserName, int createUserType, string createUserTypeDesc,
		uint64_t updateUserId, string updateUserName, string updateTime, string createTime) : VehicleDO()
	{
		this->setVehicleId(vehicleId);
		this->setEnterpriseId(enterpriseId);
		this->setBusinessMode(businessMode);
		this->setShorthand(shorthand);
		this->setVehicleNumber(vehicleNumber);
		this->setProvince(province);
		this->setProvinceName(provinceName);
		this->setCity(city);
		this->setCityName(cityName);
		this->setDistrict(district);
		this->setDistrictName(districtName);
		this->setVehiclePlateColorCode(vehiclePlateColorCode);
		this->setVehicleType(vehicleType);
		this->setGrossMass(grossMass);
		this->setVehicleTonnage(vehicleTonnage);
		this->setCurbWeight(curbWeight);
		this->setTractionWeight(tractionWeight);
		this->setGabarite(gabarite);
		this->setOwner(owner);
		this->setOwnerType(ownerType);
		this->setVin(vin);
		this->setLicenseNo(licenseNo);
		this->setNature(nature);
		this->setEngineNumber(engineNumber);
		this->setVehicleRegistrationCertificateNo(vehicleRegistrationCertificateNo);
		this->setVehicleEnergyType(vehicleEnergyType);
		this->setBracketId(bracketId);
		this->setDrivingLicenseAttachment(drivingLicenseAttachment);
		this->setIssuingOrganizations(issuingOrganizations);
		this->setRegisterDate(registerDate);
		this->setIssueDate(issueDate);
		this->setExpireDate(expireDate);
		this->setDrivingLicenseEctypeAttachment(drivingLicenseEctypeAttachment);
		this->setRoadTransportCertificateNumber(roadTransportCertificateNumber);
		this->setRoadTransportCertificateAttachment(roadTransportCertificateAttachment);
		this->setRoadTransportBusinessLicenseNumber(roadTransportBusinessLicenseNumber);
		this->setRoadTransportCertificateExpireDate(roadTransportCertificateExpireDate);
		this->setRoadTransportCertificateStartDate(roadTransportCertificateStartDate);
		this->setVehicleAuditExpireDate(vehicleAuditExpireDate);
		this->setRelyEnterpriseName(relyEnterpriseName);
		this->setRelyEnterpriseAttachment(relyEnterpriseAttachment);
		this->setRelyEnterpriseExpireDate(relyEnterpriseExpireDate);
		this->setRelyEnterpriseBusinessLicenseAttachment(relyEnterpriseBusinessLicenseAttachment);
		this->setRelyEnterpriseUnifiedSocialCreditCode(relyEnterpriseUnifiedSocialCreditCode);
		this->setRelyEnterpriseRoadTransportBusinessLicenseNumber(relyEnterpriseRoadTransportBusinessLicenseNumber);
		this->setRelyEnterpriseRoadTransportBusinessLicenseAttachment(relyEnterpriseRoadTransportBusinessLicenseAttachment);
		this->setRelyEnterpriseRoadTransportBusinessLicenseIssueDate(relyEnterpriseRoadTransportBusinessLicenseIssueDate);
		this->setRelyEnterpriseRoadTransportBusinessLicenseExpireDate(relyEnterpriseRoadTransportBusinessLicenseExpireDate);
		this->setManagerId(managerId);
		this->setModel(model);
		this->setReceiveUserName(receiveUserName);
		this->setReceiveBankName(receiveBankName);
		this->setReceiveBankNo(receiveBankNo);
		this->setRemark(remark);
		this->setAuditRemark(auditRemark);
		this->setAuditStatus(auditStatus);
		this->setDisabledFlag(disabledFlag);
		this->setDeletedFlag(deletedFlag);
		this->setCreateUserId(createUserId);
		this->setCreateUserName(createUserName);
		this->setCreateUserType(createUserType);
		this->setCreateUserTypeDesc(createUserTypeDesc);
		this->setUpdateUserId(updateUserId);
		this->setUpdateUserName(updateUserName);
		this->setUpdateTime(updateTime);
		this->setCreateTime(createTime);
	}
};

typedef std::shared_ptr<VehicleDO> PtrVehicleDO;
#endif // !_VEHICLE_DO_H_