#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/23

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

#include "domain/GlobalInclude.h"

#include <algorithm>
#include <cstddef>

#include OATPP_CODEGEN_BEGIN(DTO)

// 车辆主键必填，其余字段按需提交，省略时保留原值。
class VehicleModifyDTO : public oatpp::DTO
{
    DTO_INIT(VehicleModifyDTO, DTO);

    API_DTO_FIELD_REQUIRE(Int64, vehicleId, ZH_WORDS_GETTER("vehicle.modify.field.vehicle-id"), true);
    API_DTO_FIELD_DEFAULT(Int32, businessMode, ZH_WORDS_GETTER("vehicle.modify.field.business-mode"));
    API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("vehicle.modify.field.vehicle-number"));
    API_DTO_FIELD_DEFAULT(String, vehicleType, ZH_WORDS_GETTER("vehicle.modify.field.vehicle-type"));
    API_DTO_FIELD_DEFAULT(String, owner, ZH_WORDS_GETTER("vehicle.field.owner"));
    API_DTO_FIELD_DEFAULT(String, shorthand, ZH_WORDS_GETTER("vehicle.modify.field.shorthand"));
    API_DTO_FIELD_DEFAULT(Int32, vehiclePlateColorCode, ZH_WORDS_GETTER("vehicle.field.vehicle-plate-color-code"));
    API_DTO_FIELD_DEFAULT(String, vin, ZH_WORDS_GETTER("vehicle.field.vin"));
    API_DTO_FIELD_DEFAULT(String, licenseNo, ZH_WORDS_GETTER("vehicle.field.license-no"));
    API_DTO_FIELD_DEFAULT(String, nature, ZH_WORDS_GETTER("vehicle.field.nature"));
    API_DTO_FIELD_DEFAULT(String, engineNumber, ZH_WORDS_GETTER("vehicle.field.engine-number"));
    API_DTO_FIELD_DEFAULT(String, registrationCertificateNo, ZH_WORDS_GETTER("vehicle.field.vehicle-registration-certificate-no"));
    API_DTO_FIELD_DEFAULT(String, vehicleEnergyType, ZH_WORDS_GETTER("vehicle.field.vehicle-energy-type"));
    API_DTO_FIELD_DEFAULT(String, model, ZH_WORDS_GETTER("vehicle.field.model"));
    API_DTO_FIELD_DEFAULT(Int64, managerId, ZH_WORDS_GETTER("vehicle.field.manager-id"));
    API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("vehicle.field.remark"));

    DTO_FIELD(UInt32, province);
    DTO_FIELD(String, provinceName);
    DTO_FIELD(UInt32, city);
    DTO_FIELD(String, cityName);
    DTO_FIELD(UInt32, district);
    DTO_FIELD(String, districtName);
    DTO_FIELD(String, vehicleAuditExpireDate);
    DTO_FIELD(Int64, bracketId);
    DTO_FIELD(Int64, drivingLicenseAttachmentFileId);
    DTO_FIELD(Int64, drivingLicenseCopyAttachmentFileId);
    DTO_FIELD(String, issuingOrganizations);
    DTO_FIELD(String, registerDate);
    DTO_FIELD(String, issueDate);
    DTO_FIELD(String, drivingLicenseExpireDate);
    DTO_FIELD(Float64, grossMass);
    DTO_FIELD(Float64, curbWeight);
    DTO_FIELD(Float64, vehicleTonnage);
    DTO_FIELD(Float64, tractionWeight);
    DTO_FIELD(String, gabarite);
    DTO_FIELD(Int32, ownerType);
    DTO_FIELD(Int64, roadTransportCertificateAttachmentFileId);
    DTO_FIELD(String, roadTransportCertificateNumber);
    DTO_FIELD(String, roadTransportBusinessLicenseNumber);
    DTO_FIELD(String, roadTransportCertificateStartDate);
    DTO_FIELD(String, roadTransportCertificateExpireDate);
    DTO_FIELD(String, relyEnterpriseName);
    DTO_FIELD(Int64, relyEnterpriseAttachmentFileId);
    DTO_FIELD(String, relyEnterpriseExpireDate);
    DTO_FIELD(String, receiveUserName);
    DTO_FIELD(String, receiveBankName);
    DTO_FIELD(String, receiveBankNo);

public:
    oatpp::String validate() const
    {
        if (!vehicleId || vehicleId <= 0)
        {
            return ZH_WORDS_GETTER("vehicle.modify.error.vehicle-id");
        }
        if (businessMode && (businessMode < 1 || businessMode > 3))
        {
            return ZH_WORDS_GETTER("vehicle.error.business-mode");
        }
        if (vehicleNumber && vehicleNumber->find_first_not_of(" \t\r\n") == std::string::npos)
        {
            return ZH_WORDS_GETTER("vehicle.error.vehicle-number");
        }
        if (managerId && managerId < 0)
        {
            return ZH_WORDS_GETTER("vehicle.modify.error.manager-id");
        }

        for (const auto& id : {bracketId, drivingLicenseAttachmentFileId, drivingLicenseCopyAttachmentFileId,
                               roadTransportCertificateAttachmentFileId, relyEnterpriseAttachmentFileId})
        {
            if (id.getValue(0) < 0)
            {
                return ZH_WORDS_GETTER("vehicle.modify.error.attachment-id");
            }
        }
        for (const auto& mass : {grossMass, curbWeight, vehicleTonnage, tractionWeight})
        {
            if (mass.getValue(0) < 0)
            {
                return ZH_WORDS_GETTER("vehicle.error.mass");
            }
        }

        const struct
        {
            const oatpp::String& value;
            std::size_t maxLength;
            const char* name;
        } fields[] = {
            {vehicleNumber, 100, "vehicleNumber"}, {vehicleType, 35, "vehicleType"},
            {owner, 100, "owner"}, {vin, 50, "vin"}, {licenseNo, 100, "licenseNo"},
            {nature, 100, "nature"}, {engineNumber, 100, "engineNumber"},
            {registrationCertificateNo, 100, "registrationCertificateNo"},
            {vehicleEnergyType, 50, "vehicleEnergyType"}, {model, 100, "model"},
            {provinceName, 100, "provinceName"},
            {cityName, 100, "cityName"},
            {districtName, 100, "districtName"},
            {issuingOrganizations, 255, "issuingOrganizations"},
            {gabarite, 100, "gabarite"},
            {roadTransportCertificateNumber, 255, "roadTransportCertificateNumber"},
            {roadTransportBusinessLicenseNumber, 255, "roadTransportBusinessLicenseNumber"},
            {relyEnterpriseName, 100, "relyEnterpriseName"},
            {receiveUserName, 100, "receiveUserName"},
            {receiveBankName, 100, "receiveBankName"},
            {receiveBankNo, 100, "receiveBankNo"}
        };
        for (const auto& field : fields)
        {
            if (!field.value)
            {
                continue;
            }
            const auto length = std::count_if(field.value->begin(), field.value->end(),
                [](unsigned char byte) { return (byte & 0xC0) != 0x80; });
            if (static_cast<std::size_t>(length) > field.maxLength)
            {
                return ZH_WORDS_GETTER("vehicle.modify.error.field-length") +
                       " " + field.name + " (" + std::to_string(field.maxLength) + ")";
            }
        }
        return nullptr;
    }
};

#include OATPP_CODEGEN_END(DTO)
