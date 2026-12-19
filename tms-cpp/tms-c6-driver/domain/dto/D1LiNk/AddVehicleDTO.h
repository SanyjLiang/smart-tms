#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/21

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
#ifndef TMS_C6_ADD_VEHICLE_DTO_H
#define TMS_C6_ADD_VEHICLE_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Editable fields from the driver form. Vehicle identity and audit fields are server-owned.
class AddVehicleDTO : public oatpp::DTO
{
    DTO_INIT(AddVehicleDTO, DTO);

    API_DTO_FIELD_REQUIRE(oatpp::Int32, businessMode, ZH_WORDS_GETTER("vehicle.field.businessMode"), true);
    API_DTO_FIELD_REQUIRE(oatpp::String, vehicleNumber, ZH_WORDS_GETTER("vehicle.field.vehicleNumber"), true);
    API_DTO_FIELD_REQUIRE(oatpp::String, shorthand, ZH_WORDS_GETTER("vehicle.field.shorthand"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Int32, province, ZH_WORDS_GETTER("vehicle.field.province"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Int32, city, ZH_WORDS_GETTER("vehicle.field.city"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Int32, district, ZH_WORDS_GETTER("vehicle.field.district"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, vehicleAuditExpireDate, ZH_WORDS_GETTER("vehicle.field.vehicleAuditExpireDate"), false);
    API_DTO_FIELD_REQUIRE(oatpp::UInt64, bracketId, ZH_WORDS_GETTER("vehicle.field.bracketId"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, model, ZH_WORDS_GETTER("vehicle.field.model"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, engineNumber, ZH_WORDS_GETTER("vehicle.field.engineNumber"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, vehicleRegistrationCertificateNo, ZH_WORDS_GETTER("vehicle.field.vehicleRegistrationCertificateNo"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, remark, ZH_WORDS_GETTER("vehicle.field.remark"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, drivingLicenseAttachment, ZH_WORDS_GETTER("vehicle.field.drivingLicenseAttachment"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, drivingLicenseEctypeAttachment, ZH_WORDS_GETTER("vehicle.field.drivingLicenseEctypeAttachment"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Int32, vehiclePlateColorCode, ZH_WORDS_GETTER("vehicle.field.vehiclePlateColorCode"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, vehicleType, ZH_WORDS_GETTER("vehicle.field.vehicleType"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, vin, ZH_WORDS_GETTER("vehicle.field.vin"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, issuingOrganizations, ZH_WORDS_GETTER("vehicle.field.issuingOrganizations"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, registerDate, ZH_WORDS_GETTER("vehicle.field.registerDate"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, issueDate, ZH_WORDS_GETTER("vehicle.field.issueDate"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Float64, grossMass, ZH_WORDS_GETTER("vehicle.field.grossMass"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Float64, curbWeight, ZH_WORDS_GETTER("vehicle.field.curbWeight"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Float64, vehicleTonnage, ZH_WORDS_GETTER("vehicle.field.vehicleTonnage"), false);
    API_DTO_FIELD_REQUIRE(oatpp::Float64, tractionWeight, ZH_WORDS_GETTER("vehicle.field.tractionWeight"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, gabarite, ZH_WORDS_GETTER("vehicle.field.gabarite"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, vehicleEnergyType, ZH_WORDS_GETTER("vehicle.field.vehicleEnergyType"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, owner, ZH_WORDS_GETTER("vehicle.field.owner"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, nature, ZH_WORDS_GETTER("vehicle.field.nature"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, roadTransportCertificateAttachment, ZH_WORDS_GETTER("vehicle.field.roadTransportCertificateAttachment"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, roadTransportCertificateNumber, ZH_WORDS_GETTER("vehicle.field.roadTransportCertificateNumber"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, roadTransportBusinessLicenseNumber, ZH_WORDS_GETTER("vehicle.field.roadTransportBusinessLicenseNumber"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, roadTransportCertificateStartDate, ZH_WORDS_GETTER("vehicle.field.roadTransportCertificateStartDate"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, roadTransportCertificateExpireDate, ZH_WORDS_GETTER("vehicle.field.roadTransportCertificateExpireDate"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, relyEnterpriseAttachment, ZH_WORDS_GETTER("vehicle.field.relyEnterpriseAttachment"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, relyEnterpriseExpireDate, ZH_WORDS_GETTER("vehicle.field.relyEnterpriseExpireDate"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, receiveUserName, ZH_WORDS_GETTER("vehicle.field.receiveUserName"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, receiveBankName, ZH_WORDS_GETTER("vehicle.field.receiveBankName"), false);
    API_DTO_FIELD_REQUIRE(oatpp::String, receiveBankNo, ZH_WORDS_GETTER("vehicle.field.receiveBankNo"), false);

public:
    static Wrapper createExample()
    {
        auto example = createShared();
        fillExample(*example.get());
        return example;
    }

protected:
    static void fillExample(AddVehicleDTO& example)
    {
        example.businessMode = 1;
        example.vehicleNumber = u8"\u4eacA12345";
        example.shorthand = "JA12345";
        example.province = 110000;
        example.city = 110100;
        example.district = 110101;
        example.vehicleAuditExpireDate = "2027-11-21";
        example.bracketId = 1;
        example.model = "TEST-MODEL";
        example.engineNumber = "ENGINE123456";
        example.vehicleRegistrationCertificateNo = "REG123456";
        example.remark = "example";
        example.drivingLicenseAttachment = "";
        example.drivingLicenseEctypeAttachment = "";
        example.vehiclePlateColorCode = 1;
        example.vehicleType = "H11";
        example.vin = "LTEST123456789012";
        example.issuingOrganizations = "example";
        example.registerDate = "2025-01-01";
        example.issueDate = "2025-01-02";
        example.grossMass = 18000.0;
        example.curbWeight = 8000.0;
        example.vehicleTonnage = 10000.0;
        example.tractionWeight = 0.0;
        example.gabarite = "9000x2500x3500";
        example.vehicleEnergyType = "B";
        example.owner = "example";
        example.nature = "example";
        example.roadTransportCertificateAttachment = "";
        example.roadTransportCertificateNumber = "ROAD123456";
        example.roadTransportBusinessLicenseNumber = "LICENSE123456";
        example.roadTransportCertificateStartDate = "2025-01-01";
        example.roadTransportCertificateExpireDate = "2027-11-21";
        example.relyEnterpriseAttachment = "";
        example.relyEnterpriseExpireDate = "2027-11-21";
        example.receiveUserName = "example";
        example.receiveBankName = "example";
        example.receiveBankNo = "6222000000000000";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // TMS_C6_ADD_VEHICLE_DTO_H
