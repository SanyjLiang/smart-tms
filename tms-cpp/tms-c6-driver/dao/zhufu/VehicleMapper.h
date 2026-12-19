#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/12/02 10:00:00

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
#ifndef _VEHICLE_MAPPER_
#define _VEHICLE_MAPPER_

#include <cstdint>
#include <string>
#include "Mapper.h"
#include "../../domain/do/yirihuaqi/VehicleDO.h"
#include "../../domain/do/zhufu/VehicleViewDO.h"

/**
 * Row mapper for the full t_vehicle record, filled by column label.
 * The DO carries the bigint ids as strings, so they are read with getString.
 */
class VehicleMapper : public Mapper<VehicleDO>
{
private:
	static std::string readString(ResultSet* resultSet, const char* column)
	{
		return resultSet->isNull(column) ? std::string() : std::string(resultSet->getString(column));
	}
	static int readInt(ResultSet* resultSet, const char* column)
	{
		return resultSet->isNull(column) ? 0 : resultSet->getInt(column);
	}
public:
	VehicleDO mapper(ResultSet* resultSet) const override
	{
		VehicleDO data;
		data.setVehicleId(readString(resultSet, "vehicle_id"));
		data.setEnterpriseId(readString(resultSet, "enterprise_id"));
		data.setBusinessMode(readInt(resultSet, "business_mode"));
		data.setShorthand(readString(resultSet, "shorthand"));
		data.setVehicleNumber(readString(resultSet, "vehicle_number"));
		data.setProvince(readInt(resultSet, "province"));
		data.setProvinceName(readString(resultSet, "province_name"));
		data.setCity(readInt(resultSet, "city"));
		data.setCityName(readString(resultSet, "city_name"));
		data.setDistrict(readInt(resultSet, "district"));
		data.setDistrictName(readString(resultSet, "district_name"));
		data.setVehiclePlateColorCode(readInt(resultSet, "vehicle_plate_color_code"));
		data.setVehicleType(readString(resultSet, "vehicle_type"));
		data.setGrossMass(readString(resultSet, "gross_mass"));
		data.setVehicleTonnage(readString(resultSet, "vehicle_tonnage"));
		data.setCurbWeight(readString(resultSet, "curb_weight"));
		data.setTractionWeight(readString(resultSet, "traction_weight"));
		data.setGabarite(readString(resultSet, "gabarite"));
		data.setOwner(readString(resultSet, "owner"));
		data.setOwnerType(readInt(resultSet, "owner_type"));
		data.setVin(readString(resultSet, "vin"));
		data.setLicenseNo(readString(resultSet, "license_no"));
		data.setNature(readString(resultSet, "nature"));
		data.setEngineNumber(readString(resultSet, "engine_number"));
		data.setVehicleRegistrationCertificateNo(readString(resultSet, "vehicle_registration_certificate_no"));
		data.setVehicleEnergyType(readString(resultSet, "vehicle_energy_type"));
		data.setBracketId(readString(resultSet, "bracket_id"));
		data.setDrivingLicenseAttachment(readString(resultSet, "driving_license_attachment"));
		data.setIssuingOrganizations(readString(resultSet, "issuing_organizations"));
		data.setRegisterDate(readString(resultSet, "register_date"));
		data.setIssueDate(readString(resultSet, "issue_date"));
		data.setExpireDate(readString(resultSet, "expire_date"));
		data.setDrivingLicenseEctypeAttachment(readString(resultSet, "driving_license_ectype_attachment"));
		data.setRoadTransportCertificateNumber(readString(resultSet, "road_transport_certificate_number"));
		data.setRoadTransportCertificateAttachment(readString(resultSet, "road_transport_certificate_attachment"));
		data.setRoadTransportBusinessLicenseNumber(readString(resultSet, "road_transport_business_license_number"));
		data.setRoadTransportCertificateExpireDate(readString(resultSet, "road_transport_certificate_expire_date"));
		data.setRoadTransportCertificateStartDate(readString(resultSet, "road_transport_certificate_start_date"));
		data.setVehicleAuditExpireDate(readString(resultSet, "vehicle_audit_expire_date"));
		data.setRelyEnterpriseName(readString(resultSet, "rely_enterprise_name"));
		data.setRelyEnterpriseAttachment(readString(resultSet, "rely_enterprise_attachment"));
		data.setRelyEnterpriseExpireDate(readString(resultSet, "rely_enterprise_expire_date"));
		data.setRelyEnterpriseBusinessLicenseAttachment(readString(resultSet, "rely_enterprise_business_license_attachment"));
		data.setRelyEnterpriseUnifiedSocialCreditCode(readString(resultSet, "rely_enterprise_unified_social_credit_code"));
		data.setRelyEnterpriseRoadTransportBusinessLicenseNumber(readString(resultSet, "rely_enterprise_road_transport_business_license_number"));
		data.setRelyEnterpriseRoadTransportBusinessLicenseAttachment(readString(resultSet, "rely_enterprise_road_transport_business_license_attachment"));
		data.setRelyEnterpriseRoadTransportBusinessLicenseIssueDate(readString(resultSet, "rely_enterprise_road_transport_business_license_issue_date"));
		data.setRelyEnterpriseRoadTransportBusinessLicenseExpireDate(readString(resultSet, "rely_enterprise_road_transport_business_license_expire_date"));
		data.setManagerId(readString(resultSet, "manager_id"));
		data.setModel(readString(resultSet, "model"));
		data.setReceiveUserName(readString(resultSet, "receive_user_name"));
		data.setReceiveBankName(readString(resultSet, "receive_bank_name"));
		data.setReceiveBankNo(readString(resultSet, "receive_bank_no"));
		data.setRemark(readString(resultSet, "remark"));
		data.setAuditRemark(readString(resultSet, "audit_remark"));
		data.setAuditStatus(readInt(resultSet, "audit_status"));
		data.setDisabledFlag(readInt(resultSet, "disabled_flag"));
		data.setDeletedFlag(readInt(resultSet, "deleted_flag"));
		data.setCreateUserId(readString(resultSet, "create_user_id"));
		data.setCreateUserName(readString(resultSet, "create_user_name"));
		data.setCreateUserType(readInt(resultSet, "create_user_type"));
		data.setCreateUserTypeDesc(readString(resultSet, "create_user_type_desc"));
		data.setUpdateUserId(readString(resultSet, "update_user_id"));
		data.setUpdateUserName(readString(resultSet, "update_user_name"));
		data.setUpdateTime(readString(resultSet, "update_time"));
		data.setCreateTime(readString(resultSet, "create_time"));
		return data;
	}
};

/**
 * Shared-pointer row mapper for the full t_vehicle record.
 */
class PtrVehicleMapper : public Mapper<PtrVehicleDO>
{
public:
	PtrVehicleDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<VehicleDO>();
		*data = VehicleMapper().mapper(resultSet);
		return data;
	}
};

/**
 * Row mapper for one row of the vehicle list (t_vehicle + joined trailer plate).
 */
class VehicleViewMapper : public Mapper<VehicleViewDO>
{
public:
	VehicleViewDO mapper(ResultSet* resultSet) const override
	{
		VehicleViewDO data;
		data.setVehicleId(resultSet->isNull("vehicle_id") ? 0 : resultSet->getInt64("vehicle_id"));
		data.setVehicleNumber(resultSet->isNull("vehicle_number") ? std::string() : std::string(resultSet->getString("vehicle_number")));
		data.setTrailerPlateNo(resultSet->isNull("trailer_plate_no") ? std::string() : std::string(resultSet->getString("trailer_plate_no")));
		data.setVehicleType(resultSet->isNull("vehicle_type") ? std::string() : std::string(resultSet->getString("vehicle_type")));
		data.setOwner(resultSet->isNull("owner") ? std::string() : std::string(resultSet->getString("owner")));
		data.setBusinessMode(resultSet->isNull("business_mode") ? 0 : resultSet->getInt("business_mode"));
		data.setAuditStatus(resultSet->isNull("audit_status") ? 0 : resultSet->getInt("audit_status"));
		return data;
	}
};

/**
 * Row mapper that reads the first selected string column
 * (used by the trailer plate and the manager name lookups).
 */
class SingleStringMapper : public Mapper<std::string>
{
public:
	std::string mapper(ResultSet* resultSet) const override
	{
		return resultSet->isNull(1) ? std::string() : std::string(resultSet->getString(1));
	}
};

/**
 * One driver-name row of the vehicle-driver relation.
 */
struct VehicleDriverRow
{
	std::int64_t vehicleId = 0;
	std::string driverName;
};

/**
 * Row mapper for the batch vehicle-driver query.
 */
class VehicleDriverMapper : public Mapper<VehicleDriverRow>
{
public:
	VehicleDriverRow mapper(ResultSet* resultSet) const override
	{
		VehicleDriverRow data;
		data.vehicleId = resultSet->isNull(1) ? 0 : resultSet->getInt64(1);
		data.driverName = resultSet->isNull(2) ? std::string() : std::string(resultSet->getString(2));
		return data;
	}
};

#endif // !_VEHICLE_MAPPER_
