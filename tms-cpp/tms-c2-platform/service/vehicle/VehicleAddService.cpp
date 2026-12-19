/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/30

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

#include "stdafx.h"
#include "VehicleAddService.h"
#include "DbInit.h"
#include "dao/vehicle/VehicleAddDAO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/vehicle/VehicleAddDTO.h"
#include <stdexcept>
#include <vector>

namespace {

template<class Value, class Setter>
void setIfPresent(VehicleDO& vehicle, Setter setter, const Value& value)
{
    if (value)
    {
        (vehicle.*setter)(*value);
    }
}

using TextSetter = void (VehicleDO::*)(std::string);

void setDate(VehicleDO& vehicle, TextSetter setter, const oatpp::String& date)
{
    if (date && !date->empty())
    {
        (vehicle.*setter)(*date + " 00:00:00");
    }
}

void setAttachmentKeys(VehicleDO& vehicle, TextSetter setter,
                       const oatpp::List<VehicleFileReferenceDTO::Wrapper>& files)
{
    if (!files || files->empty())
    {
        return;
    }

    // Match the comma-separated file keys stored by the vehicle form.
    std::string keys;
    for (const auto& file : *files)
    {
        if (!keys.empty())
        {
            keys += ',';
        }
        keys += *file->fileKey;
    }
    (vehicle.*setter)(keys);
}

void fillVehicle(VehicleDO& vehicle, const VehicleAddDTO& dto)
{
    setIfPresent(vehicle, &VehicleDO::setVehicleNumber, dto.vehicleNumber);
    setIfPresent(vehicle, &VehicleDO::setShorthand, dto.shorthand);
    setIfPresent(vehicle, &VehicleDO::setBusinessMode, dto.businessMode);
    setIfPresent(vehicle, &VehicleDO::setVehiclePlateColorCode, dto.vehiclePlateColorCode);
    setIfPresent(vehicle, &VehicleDO::setVehicleType, dto.vehicleType);
    setIfPresent(vehicle, &VehicleDO::setBracketId, dto.bracketId);
    setIfPresent(vehicle, &VehicleDO::setManagerId, dto.managerId);
    setIfPresent(vehicle, &VehicleDO::setProvince, dto.province);
    setIfPresent(vehicle, &VehicleDO::setProvinceName, dto.provinceName);
    setIfPresent(vehicle, &VehicleDO::setCity, dto.city);
    setIfPresent(vehicle, &VehicleDO::setCityName, dto.cityName);
    setIfPresent(vehicle, &VehicleDO::setDistrict, dto.district);
    setIfPresent(vehicle, &VehicleDO::setDistrictName, dto.districtName);
    setIfPresent(vehicle, &VehicleDO::setOwner, dto.owner);
    setIfPresent(vehicle, &VehicleDO::setOwnerType, dto.ownerType);
    setIfPresent(vehicle, &VehicleDO::setVin, dto.vin);
    setIfPresent(vehicle, &VehicleDO::setModel, dto.model);
    setIfPresent(vehicle, &VehicleDO::setNature, dto.nature);
    setIfPresent(vehicle, &VehicleDO::setEngineNumber, dto.engineNumber);
    setIfPresent(vehicle, &VehicleDO::setVehicleEnergyType, dto.vehicleEnergyType);
    setIfPresent(vehicle, &VehicleDO::setGrossMass, dto.grossMass);
    setIfPresent(vehicle, &VehicleDO::setVehicleTonnage, dto.vehicleTonnage);
    setIfPresent(vehicle, &VehicleDO::setCurbWeight, dto.curbWeight);
    setIfPresent(vehicle, &VehicleDO::setTractionWeight, dto.tractionWeight);
    setIfPresent(vehicle, &VehicleDO::setGabarite, dto.gabarite);
    setIfPresent(vehicle, &VehicleDO::setRegistrationCertificateNo, dto.vehicleRegistrationCertificateNo);
    setIfPresent(vehicle, &VehicleDO::setLicenseNo, dto.licenseNo);
    setIfPresent(vehicle, &VehicleDO::setIssuingOrganizations, dto.issuingOrganizations);
    setDate(vehicle, &VehicleDO::setRegisterDate, dto.registerDate);
    setDate(vehicle, &VehicleDO::setIssueDate, dto.issueDate);
    setDate(vehicle, &VehicleDO::setExpireDate, dto.expireDate);
    setAttachmentKeys(vehicle, &VehicleDO::setDrivingLicenseAttachment, dto.drivingLicenseAttachment);
    setAttachmentKeys(vehicle, &VehicleDO::setDrivingLicenseEctypeAttachment, dto.drivingLicenseEctypeAttachment);
    setIfPresent(vehicle, &VehicleDO::setRoadTransportCertificateNumber, dto.roadTransportCertificateNumber);
    setIfPresent(vehicle, &VehicleDO::setRoadTransportBusinessLicenseNumber, dto.roadTransportBusinessLicenseNumber);
    setDate(vehicle, &VehicleDO::setRoadTransportCertificateStartDate, dto.roadTransportCertificateStartDate);
    setDate(vehicle, &VehicleDO::setRoadTransportCertificateExpireDate, dto.roadTransportCertificateExpireDate);
    setAttachmentKeys(vehicle, &VehicleDO::setRoadTransportCertificateAttachment, dto.roadTransportCertificateAttachment);
    setDate(vehicle, &VehicleDO::setVehicleAuditExpireDate, dto.vehicleAuditExpireDate);
    setIfPresent(vehicle, &VehicleDO::setRelyEnterpriseName, dto.relyEnterpriseName);
    setAttachmentKeys(vehicle, &VehicleDO::setRelyEnterpriseAttachment, dto.relyEnterpriseAttachment);
    setDate(vehicle, &VehicleDO::setRelyEnterpriseExpireDate, dto.relyEnterpriseExpireDate);
    setAttachmentKeys(vehicle, &VehicleDO::setRelyEnterpriseBusinessLicenseAttachment,
                      dto.relyEnterpriseBusinessLicenseAttachment);
    setIfPresent(vehicle, &VehicleDO::setRelyEnterpriseUnifiedSocialCreditCode,
                 dto.relyEnterpriseUnifiedSocialCreditCode);
    setIfPresent(vehicle, &VehicleDO::setRelyEnterpriseRoadTransportBusinessLicenseNumber,
                 dto.relyEnterpriseRoadTransportBusinessLicenseNumber);
    setAttachmentKeys(vehicle, &VehicleDO::setRelyEnterpriseRoadTransportBusinessLicenseAttachment,
                      dto.relyEnterpriseRoadTransportBusinessLicenseAttachment);
    setDate(vehicle, &VehicleDO::setRelyEnterpriseRoadTransportBusinessLicenseIssueDate,
            dto.relyEnterpriseRoadTransportBusinessLicenseIssueDate);
    setDate(vehicle, &VehicleDO::setRelyEnterpriseRoadTransportBusinessLicenseExpireDate,
            dto.relyEnterpriseRoadTransportBusinessLicenseExpireDate);
    setIfPresent(vehicle, &VehicleDO::setReceiveUserName, dto.receiveUserName);
    setIfPresent(vehicle, &VehicleDO::setReceiveBankName, dto.receiveBankName);
    setIfPresent(vehicle, &VehicleDO::setReceiveBankNo, dto.receiveBankNo);
    setIfPresent(vehicle, &VehicleDO::setRemark, dto.remark);
}

} // namespace

void VehicleAddService::addVehicle(const VehicleAddDTO& dto, const PayloadDTO& payload, std::int64_t operatorId) const
{
    if (!DbInit::getConnPool())
    {
        throw std::runtime_error("Vehicle database pool is not initialized.");
    }
    VehicleAddDAO dao;
    const auto vehicleId = dao.allocateId();
    VehicleDO vehicle;
    fillVehicle(vehicle, dto);
    vehicle.setVehicleId(vehicleId);
    vehicle.setEnterpriseId(payload.getEnterpriseId());
    vehicle.setCreateUserId(operatorId);
    vehicle.setCreateUserName(payload.getUsername());
    vehicle.setCreateUserType(payload.getUserType());
    vehicle.setCreateUserTypeDesc(payload.getUserTypeDesc());

    std::vector<PtrDriverVehicleDO> driverBindings;
    if (dto.driverIdList)
    {
        driverBindings.reserve(dto.driverIdList->size());
        for (const auto& driverId : *dto.driverIdList)
        {
            auto binding = std::make_shared<DriverVehicleDO>();
            binding->setDriverVehicleId(dao.allocateId());
            binding->setVehicleId(vehicleId);
            binding->setDriverId(*driverId);
            driverBindings.push_back(binding);
        }
    }

    // The DAO inserts both records in one transaction; the database defaults to pending review.
    dao.insertWithDrivers(vehicle, driverBindings);
}
