#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/24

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

#ifndef _VEHICLE_DETAIL_DTO_
#define _VEHICLE_DETAIL_DTO_

#include "VehicleFileReferenceDTO.h"

#include "domain/dto/driver/DriverVehicleDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Vehicle detail object, aligned with reference system VehicleBaseDTO + VehicleVO + VehicleDetailVO.
 */
class VehicleDetailDTO : public oatpp::DTO
{
	DTO_INIT(VehicleDetailDTO, DTO);
    DTO_FIELD(List<DriverVehicleDTO::Wrapper>, driverVehicleList);

	// Identity and list fields.
	API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-id"));
	API_DTO_FIELD_DEFAULT(String, enterpriseName, ZH_WORDS_GETTER("vehicle.detail.field.enterprise-name"));
	API_DTO_FIELD_DEFAULT(String, managerName, ZH_WORDS_GETTER("vehicle.detail.field.manager-name"));
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("vehicle.detail.field.create-user-name"));
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("vehicle.detail.field.create-time"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("vehicle.detail.field.audit-status"));
	API_DTO_FIELD_DEFAULT(Boolean, disabledFlag, ZH_WORDS_GETTER("vehicle.detail.field.disabled-flag"));

	// Basic vehicle info.
	API_DTO_FIELD_DEFAULT(String, shorthand, ZH_WORDS_GETTER("vehicle.detail.field.shorthand"));
	API_DTO_FIELD_DEFAULT(UInt32, province, ZH_WORDS_GETTER("vehicle.detail.field.province"));
	API_DTO_FIELD_DEFAULT(String, provinceName, ZH_WORDS_GETTER("vehicle.detail.field.province-name"));
	API_DTO_FIELD_DEFAULT(UInt32, city, ZH_WORDS_GETTER("vehicle.detail.field.city"));
	API_DTO_FIELD_DEFAULT(String, cityName, ZH_WORDS_GETTER("vehicle.detail.field.city-name"));
	API_DTO_FIELD_DEFAULT(UInt32, district, ZH_WORDS_GETTER("vehicle.detail.field.district"));
	API_DTO_FIELD_DEFAULT(String, districtName, ZH_WORDS_GETTER("vehicle.detail.field.district-name"));
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-number"));
	API_DTO_FIELD_DEFAULT(Int32, vehiclePlateColorCode, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-plate-color-code"));
	API_DTO_FIELD_DEFAULT(String, vehicleType, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-type"));
	API_DTO_FIELD_DEFAULT(Float64, grossMass, ZH_WORDS_GETTER("vehicle.detail.field.gross-mass"));
	API_DTO_FIELD_DEFAULT(Float64, vehicleTonnage, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-tonnage"));
	API_DTO_FIELD_DEFAULT(Float64, curbWeight, ZH_WORDS_GETTER("vehicle.detail.field.curb-weight"));
	API_DTO_FIELD_DEFAULT(Float64, tractionWeight, ZH_WORDS_GETTER("vehicle.detail.field.traction-weight"));
	API_DTO_FIELD_DEFAULT(String, gabarite, ZH_WORDS_GETTER("vehicle.detail.field.gabarite"));
	API_DTO_FIELD_DEFAULT(String, owner, ZH_WORDS_GETTER("vehicle.detail.field.owner"));
	API_DTO_FIELD_DEFAULT(Int32, ownerType, ZH_WORDS_GETTER("vehicle.detail.field.owner-type"));
	API_DTO_FIELD_DEFAULT(String, vin, ZH_WORDS_GETTER("vehicle.detail.field.vin"));
	API_DTO_FIELD_DEFAULT(String, licenseNo, ZH_WORDS_GETTER("vehicle.detail.field.license-no"));
	API_DTO_FIELD_DEFAULT(String, vehicleEnergyType, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-energy-type"));
	API_DTO_FIELD_DEFAULT(String, engineNumber, ZH_WORDS_GETTER("vehicle.detail.field.engine-number"));
	API_DTO_FIELD_DEFAULT(String, vehicleRegistrationCertificateNo, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-registration-certificate-no"));
	API_DTO_FIELD_DEFAULT(Int32, businessMode, ZH_WORDS_GETTER("vehicle.detail.field.business-mode"));
	API_DTO_FIELD_DEFAULT(Int64, bracketId, ZH_WORDS_GETTER("vehicle.detail.field.bracket-id"));
	API_DTO_FIELD_DEFAULT(String, bracketNo, ZH_WORDS_GETTER("vehicle.detail.field.bracket-no"));
	API_DTO_FIELD_DEFAULT(String, model, ZH_WORDS_GETTER("vehicle.detail.field.model"));
	API_DTO_FIELD_DEFAULT(String, nature, ZH_WORDS_GETTER("vehicle.detail.field.nature"));
	API_DTO_FIELD_DEFAULT(String, issuingOrganizations, ZH_WORDS_GETTER("vehicle.detail.field.issuing-organizations"));
	API_DTO_FIELD_DEFAULT(String, registerDate, ZH_WORDS_GETTER("vehicle.detail.field.register-date"));
	API_DTO_FIELD_DEFAULT(String, issueDate, ZH_WORDS_GETTER("vehicle.detail.field.issue-date"));
	API_DTO_FIELD_DEFAULT(String, expireDate, ZH_WORDS_GETTER("vehicle.detail.field.expire-date"));

	// Attachments.
	API_DTO_FIELD_DEFAULT(List<VehicleFileReferenceDTO::Wrapper>, drivingLicenseAttachment, ZH_WORDS_GETTER("vehicle.detail.field.driving-license-attachment"));
	API_DTO_FIELD_DEFAULT(List<VehicleFileReferenceDTO::Wrapper>, drivingLicenseEctypeAttachment, ZH_WORDS_GETTER("vehicle.detail.field.driving-license-ectype-attachment"));
	API_DTO_FIELD_DEFAULT(List<VehicleFileReferenceDTO::Wrapper>, roadTransportCertificateAttachment, ZH_WORDS_GETTER("vehicle.detail.field.road-transport-certificate-attachment"));
	API_DTO_FIELD_DEFAULT(List<VehicleFileReferenceDTO::Wrapper>, relyEnterpriseAttachment, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-attachment"));
	API_DTO_FIELD_DEFAULT(List<VehicleFileReferenceDTO::Wrapper>, relyEnterpriseBusinessLicenseAttachment, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-business-license-attachment"));
	API_DTO_FIELD_DEFAULT(List<VehicleFileReferenceDTO::Wrapper>, relyEnterpriseRoadTransportBusinessLicenseAttachment, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-road-transport-business-license-attachment"));

	// Road transport certificate.
	API_DTO_FIELD_DEFAULT(String, roadTransportCertificateNumber, ZH_WORDS_GETTER("vehicle.detail.field.road-transport-certificate-number"));
	API_DTO_FIELD_DEFAULT(String, roadTransportBusinessLicenseNumber, ZH_WORDS_GETTER("vehicle.detail.field.road-transport-business-license-number"));
	API_DTO_FIELD_DEFAULT(String, roadTransportCertificateStartDate, ZH_WORDS_GETTER("vehicle.detail.field.road-transport-certificate-start-date"));
	API_DTO_FIELD_DEFAULT(String, roadTransportCertificateExpireDate, ZH_WORDS_GETTER("vehicle.detail.field.road-transport-certificate-expire-date"));
	API_DTO_FIELD_DEFAULT(String, vehicleAuditExpireDate, ZH_WORDS_GETTER("vehicle.detail.field.vehicle-audit-expire-date"));

	// Rely enterprise.
	API_DTO_FIELD_DEFAULT(String, relyEnterpriseName, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-name"));
	API_DTO_FIELD_DEFAULT(String, relyEnterpriseExpireDate, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-expire-date"));
	API_DTO_FIELD_DEFAULT(String, relyEnterpriseUnifiedSocialCreditCode, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-unified-social-credit-code"));
	API_DTO_FIELD_DEFAULT(String, relyEnterpriseRoadTransportBusinessLicenseNumber, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-road-transport-business-license-number"));
	API_DTO_FIELD_DEFAULT(String, relyEnterpriseRoadTransportBusinessLicenseIssueDate, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-road-transport-business-license-issue-date"));
	API_DTO_FIELD_DEFAULT(String, relyEnterpriseRoadTransportBusinessLicenseExpireDate, ZH_WORDS_GETTER("vehicle.detail.field.rely-enterprise-road-transport-business-license-expire-date"));

	// Manager and receive info.
	API_DTO_FIELD_DEFAULT(Int64, managerId, ZH_WORDS_GETTER("vehicle.detail.field.manager-id"));
	API_DTO_FIELD_DEFAULT(String, receiveUserName, ZH_WORDS_GETTER("vehicle.detail.field.receive-user-name"));
	API_DTO_FIELD_DEFAULT(String, receiveBankName, ZH_WORDS_GETTER("vehicle.detail.field.receive-bank-name"));
	API_DTO_FIELD_DEFAULT(String, receiveBankNo, ZH_WORDS_GETTER("vehicle.detail.field.receive-bank-no"));
	API_DTO_FIELD_DEFAULT(Boolean, validateNftFlag, ZH_WORDS_GETTER("vehicle.detail.field.validate-nft-flag"));

	// Audit and remark.
	API_DTO_FIELD_DEFAULT(String, auditRemark, ZH_WORDS_GETTER("vehicle.detail.field.audit-remark"));
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("vehicle.detail.field.remark"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_VEHICLE_DETAIL_DTO_
