#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/20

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

#include "VehicleFileReferenceDTO.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <initializer_list>

#include OATPP_CODEGEN_BEGIN(DTO)

// 平台新增车辆的 JSON 请求体，涵盖车辆信息、关联人员、证照及收款资料。
class VehicleAddDTO : public oatpp::DTO
{
    DTO_INIT(VehicleAddDTO, DTO);

    DTO_FIELD(String, vehicleNumber);
    DTO_FIELD_INFO(vehicleNumber)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-number");
        info->required = true;
    }

    DTO_FIELD(String, shorthand);
    DTO_FIELD_INFO(shorthand)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.shorthand");
        info->required = true;
    }

    DTO_FIELD(Int32, businessMode);
    DTO_FIELD_INFO(businessMode)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.business-mode");
        info->required = true;
    }

    // 新建车辆时车牌颜色可留空，由用户按需选择。
    DTO_FIELD(Int32, vehiclePlateColorCode);
    DTO_FIELD_INFO(vehiclePlateColorCode)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-plate-color-code");
    }

    DTO_FIELD(String, vehicleType);
    DTO_FIELD_INFO(vehicleType)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-type");
    }

    // 牵引车型使用相应挂车的编号建立关联。
    DTO_FIELD(Int64, bracketId);
    DTO_FIELD_INFO(bracketId)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.bracket-id");
    }

    DTO_FIELD(List<Int64>, driverIdList) = List<Int64>::createShared();
    DTO_FIELD_INFO(driverIdList)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.driver-id-list");
    }

    DTO_FIELD(Int64, managerId);
    DTO_FIELD_INFO(managerId)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.manager-id");
    }

    // 车籍地按省、市、区传行政区划编码和名称。
    DTO_FIELD(UInt32, province);
    DTO_FIELD_INFO(province)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.province");
    }

    DTO_FIELD(String, provinceName);
    DTO_FIELD_INFO(provinceName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.province-name");
    }

    DTO_FIELD(UInt32, city);
    DTO_FIELD_INFO(city)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.city");
    }

    DTO_FIELD(String, cityName);
    DTO_FIELD_INFO(cityName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.city-name");
    }

    DTO_FIELD(UInt32, district);
    DTO_FIELD_INFO(district)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.district");
    }

    DTO_FIELD(String, districtName);
    DTO_FIELD_INFO(districtName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.district-name");
    }

    DTO_FIELD(String, owner);
    DTO_FIELD_INFO(owner)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.owner");
    }

    DTO_FIELD(Int32, ownerType);
    DTO_FIELD_INFO(ownerType)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.owner-type");
    }

    DTO_FIELD(String, vin);
    DTO_FIELD_INFO(vin)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vin");
    }

    DTO_FIELD(String, model);
    DTO_FIELD_INFO(model)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.model");
    }

    DTO_FIELD(String, nature);
    DTO_FIELD_INFO(nature)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.nature");
    }

    DTO_FIELD(String, engineNumber);
    DTO_FIELD_INFO(engineNumber)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.engine-number");
    }

    DTO_FIELD(String, vehicleEnergyType);
    DTO_FIELD_INFO(vehicleEnergyType)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-energy-type");
    }

    // 总质量、载质量、整备质量和准牵引质量统一按千克提交。
    DTO_FIELD(Float64, grossMass);
    DTO_FIELD_INFO(grossMass)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.gross-mass");
    }

    DTO_FIELD(Float64, vehicleTonnage);
    DTO_FIELD_INFO(vehicleTonnage)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-tonnage");
    }

    DTO_FIELD(Float64, curbWeight);
    DTO_FIELD_INFO(curbWeight)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.curb-weight");
    }

    DTO_FIELD(Float64, tractionWeight);
    DTO_FIELD_INFO(tractionWeight)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.traction-weight");
    }

    DTO_FIELD(String, gabarite);
    DTO_FIELD_INFO(gabarite)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.gabarite");
    }

    DTO_FIELD(String, vehicleRegistrationCertificateNo);
    DTO_FIELD_INFO(vehicleRegistrationCertificateNo)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-registration-certificate-no");
    }

    DTO_FIELD(String, licenseNo);
    DTO_FIELD_INFO(licenseNo)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.license-no");
    }

    DTO_FIELD(String, issuingOrganizations);
    DTO_FIELD_INFO(issuingOrganizations)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.issuing-organizations");
    }

    DTO_FIELD(String, registerDate);
    DTO_FIELD_INFO(registerDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.register-date");
    }

    DTO_FIELD(String, issueDate);
    DTO_FIELD_INFO(issueDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.issue-date");
    }

    DTO_FIELD(String, expireDate);
    DTO_FIELD_INFO(expireDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.expire-date");
    }

    // 证照附件使用文件对象数组，无附件时可以省略对应字段。
    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, drivingLicenseAttachment) = List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(drivingLicenseAttachment)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.driving-license-attachment");
    }

    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, drivingLicenseEctypeAttachment) = List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(drivingLicenseEctypeAttachment)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.driving-license-ectype-attachment");
    }

    DTO_FIELD(String, roadTransportCertificateNumber);
    DTO_FIELD_INFO(roadTransportCertificateNumber)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.road-transport-certificate-number");
    }

    DTO_FIELD(String, roadTransportBusinessLicenseNumber);
    DTO_FIELD_INFO(roadTransportBusinessLicenseNumber)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.road-transport-business-license-number");
    }

    DTO_FIELD(String, roadTransportCertificateStartDate);
    DTO_FIELD_INFO(roadTransportCertificateStartDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.road-transport-certificate-start-date");
    }

    DTO_FIELD(String, roadTransportCertificateExpireDate);
    DTO_FIELD_INFO(roadTransportCertificateExpireDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.road-transport-certificate-expire-date");
    }

    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, roadTransportCertificateAttachment) = List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(roadTransportCertificateAttachment)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.road-transport-certificate-attachment");
    }

    DTO_FIELD(String, vehicleAuditExpireDate);
    DTO_FIELD_INFO(vehicleAuditExpireDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.vehicle-audit-expire-date");
    }

    DTO_FIELD(String, relyEnterpriseName);
    DTO_FIELD_INFO(relyEnterpriseName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-name");
    }

    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, relyEnterpriseAttachment) = List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(relyEnterpriseAttachment)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-attachment");
    }

    DTO_FIELD(String, relyEnterpriseExpireDate);
    DTO_FIELD_INFO(relyEnterpriseExpireDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-expire-date");
    }

    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, relyEnterpriseBusinessLicenseAttachment) = List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(relyEnterpriseBusinessLicenseAttachment)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-business-license-attachment");
    }

    DTO_FIELD(String, relyEnterpriseUnifiedSocialCreditCode);
    DTO_FIELD_INFO(relyEnterpriseUnifiedSocialCreditCode)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-unified-social-credit-code");
    }

    DTO_FIELD(String, relyEnterpriseRoadTransportBusinessLicenseNumber);
    DTO_FIELD_INFO(relyEnterpriseRoadTransportBusinessLicenseNumber)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-road-transport-business-license-number");
    }

    DTO_FIELD(List<VehicleFileReferenceDTO::Wrapper>, relyEnterpriseRoadTransportBusinessLicenseAttachment) = List<VehicleFileReferenceDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(relyEnterpriseRoadTransportBusinessLicenseAttachment)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-road-transport-business-license-attachment");
    }

    DTO_FIELD(String, relyEnterpriseRoadTransportBusinessLicenseIssueDate);
    DTO_FIELD_INFO(relyEnterpriseRoadTransportBusinessLicenseIssueDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-road-transport-business-license-issue-date");
    }

    DTO_FIELD(String, relyEnterpriseRoadTransportBusinessLicenseExpireDate);
    DTO_FIELD_INFO(relyEnterpriseRoadTransportBusinessLicenseExpireDate)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.rely-enterprise-road-transport-business-license-expire-date");
    }

    DTO_FIELD(String, receiveUserName);
    DTO_FIELD_INFO(receiveUserName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.receive-user-name");
    }

    DTO_FIELD(String, receiveBankName);
    DTO_FIELD_INFO(receiveBankName)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.receive-bank-name");
    }

    DTO_FIELD(String, receiveBankNo);
    DTO_FIELD_INFO(receiveBankNo)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.receive-bank-no");
    }

    // 备注按移动端文本框的计数规则限制为 140 个字符。
    DTO_FIELD(String, remark);
    DTO_FIELD_INFO(remark)
    {
        info->description = ZH_WORDS_GETTER("vehicle.field.remark");
    }

public:
    static oatpp::String validateShorthand(const oatpp::String& value)
    {
        if (isBlank(value))
        {
            return ZH_WORDS_GETTER("vehicle.error.shorthand");
        }
        if (countUtf8Characters(*value) > MAX_SHORTHAND_LENGTH)
        {
            return ZH_WORDS_GETTER("vehicle.error.shorthand-length");
        }
        return nullptr;
    }

    static oatpp::String validateRemark(const oatpp::String& value)
    {
        if (value)
        {
            // 移动端按 UTF-16 代码单元限制备注长度。
            const auto utf16Length = countUtf8Characters(*value) +
                std::count_if(value->begin(), value->end(),
                              [](unsigned char byte) { return (byte & 0xF8) == 0xF0; });
            if (utf16Length > MAX_REMARK_LENGTH)
            {
                return ZH_WORDS_GETTER("vehicle.error.remark-length");
            }
        }
        return nullptr;
    }

    oatpp::String validate() const
    {
        if (isBlank(vehicleNumber))
        {
            return ZH_WORDS_GETTER("vehicle.error.vehicle-number");
        }
        if (countUtf8Characters(*vehicleNumber) > MAX_VEHICLE_NUMBER_LENGTH)
        {
            return ZH_WORDS_GETTER("vehicle.error.vehicle-number-length");
        }
        if (const auto error = validateShorthand(shorthand))
        {
            return error;
        }
        if (!businessMode || businessMode < 1 || businessMode > 3)
        {
            return ZH_WORDS_GETTER("vehicle.error.business-mode");
        }

        const bool requiresTrailer = vehicleType && !vehicleType->empty() && vehicleType->front() == 'Q';
        if (requiresTrailer && (!bracketId || bracketId <= 0))
        {
            return ZH_WORDS_GETTER("vehicle.error.bracket-id");
        }
        if (bracketId && bracketId <= 0)
        {
            return ZH_WORDS_GETTER("vehicle.error.invalid-bracket-id");
        }
        if (managerId && managerId <= 0)
        {
            return ZH_WORDS_GETTER("vehicle.error.manager-id");
        }
        if (driverIdList && std::any_of(driverIdList->begin(), driverIdList->end(),
                                       [](const auto& id) { return !id || id <= 0; }))
        {
            return ZH_WORDS_GETTER("vehicle.error.driver-id-list");
        }
        if (const auto error = validateRemark(remark))
        {
            return error;
        }

        for (const auto& mass : {grossMass, vehicleTonnage, curbWeight, tractionWeight})
        {
            if (!isValidMass(mass))
            {
                return ZH_WORDS_GETTER("vehicle.error.mass");
            }
        }
        for (const auto& date : {registerDate, issueDate, expireDate, roadTransportCertificateStartDate,
                                 roadTransportCertificateExpireDate, vehicleAuditExpireDate, relyEnterpriseExpireDate,
                                 relyEnterpriseRoadTransportBusinessLicenseIssueDate,
                                 relyEnterpriseRoadTransportBusinessLicenseExpireDate})
        {
            if (!isValidDate(date))
            {
                return ZH_WORDS_GETTER("vehicle.error.date");
            }
        }
        for (const auto& attachments : {drivingLicenseAttachment, drivingLicenseEctypeAttachment,
                                        roadTransportCertificateAttachment, relyEnterpriseAttachment,
                                        relyEnterpriseBusinessLicenseAttachment,
                                        relyEnterpriseRoadTransportBusinessLicenseAttachment})
        {
            if (attachments && std::any_of(attachments->begin(), attachments->end(),
                                           [](const auto& file) { return !file || isBlank(file->fileKey); }))
            {
                return ZH_WORDS_GETTER("vehicle.error.file-key");
            }
        }
        return nullptr;
    }

private:
    static constexpr int MAX_VEHICLE_NUMBER_LENGTH = 100;
    static constexpr int MAX_SHORTHAND_LENGTH = 100;
    static constexpr int MAX_REMARK_LENGTH = 140;
    static constexpr double MAX_MASS = 9999999.99;

    static bool isBlank(const oatpp::String& value)
    {
        return !value || value->find_first_not_of(" \t\r\n") == std::string::npos;
    }

    static std::size_t countUtf8Characters(const std::string& value)
    {
        return std::count_if(value.begin(), value.end(),
                             [](unsigned char byte) { return (byte & 0xC0) != 0x80; });
    }

    static bool isValidDate(const oatpp::String& value)
    {
        if (!value || value->empty())
        {
            return true;
        }
        if (value->size() != 10 || (*value)[4] != '-' || (*value)[7] != '-')
        {
            return false;
        }

        const auto* text = value->data();
        int year = 0;
        int month = 0;
        int day = 0;
        if (std::from_chars(text, text + 4, year).ptr != text + 4 || year < 1000 ||
            std::from_chars(text + 5, text + 7, month).ptr != text + 7 || month < 1 || month > 12 ||
            std::from_chars(text + 8, text + 10, day).ptr != text + 10 || day < 1)
        {
            return false;
        }

        constexpr int MONTH_LENGTHS[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        const bool leapDay = month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
        return day <= MONTH_LENGTHS[month - 1] + leapDay;
    }

    static bool isValidMass(const oatpp::Float64& value)
    {
        if (!value)
        {
            return true;
        }
        const auto mass = value.getValue(0.0);
        if (!std::isfinite(mass) || mass < 0 || mass > MAX_MASS)
        {
            return false;
        }
        // 容许浮点运算误差，质量字段最多保留两位小数。
        const auto hundredths = mass * 100.0;
        return std::abs(hundredths - std::round(hundredths)) <= 1e-6;
    }
};

#include OATPP_CODEGEN_END(DTO)
