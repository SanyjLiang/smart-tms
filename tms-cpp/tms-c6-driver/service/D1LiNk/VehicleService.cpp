/*
 Copyright Zero One Star. All rights reserved.

 @Author: D1LiNk
 @Date: 2026/11/28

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
#include "VehicleService.h"
#include "dao/D1LiNk/VehicleDAO.h"
#include "domain/dto/PayloadDTO.h"
#include "Message.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <string_view>

namespace
{
constexpr int32_t DRIVER_USER_TYPE = 2;

uint64_t parseId(std::string_view text)
{
    if (text.empty()) return 0;
    uint64_t id = 0;
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, id);
    return result.ec == std::errc{} && result.ptr == end && id > 0 ? id : 0;
}

bool fitsText(const std::string& text, size_t limit)
{
    const auto chars = std::count_if(text.begin(), text.end(), [](unsigned char ch) {
        return (ch & 0xc0) != 0x80;
    });
    return static_cast<size_t>(chars) <= limit;
}

bool validDate(const std::string& date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    const auto parse = [&date](size_t offset, size_t length) {
        const auto start = date.data() + offset;
        const auto end = start + length;
        if (!std::all_of(start, end, [](char ch) { return ch >= '0' && ch <= '9'; })) return -1;
        int number = 0;
        std::from_chars(start, end, number);
        return number;
    };
    const int year = parse(0, 4);
    const int month = parse(5, 2);
    const int day = parse(8, 2);
    if (year < 1000 || month < 1 || month > 12 || day < 1) return false;
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    return day <= days[month - 1] + (month == 2 && leap ? 1 : 0);
}

template<class T>
void append(VehicleWrite& vehicle, const char* name, const char* type, const T& value)
{
    vehicle.columns.push_back({name, SqlParam(type, std::make_shared<T>(value))});
}

bool collectFields(const AddVehicleDTO& dto, VehicleWrite& vehicle)
{
    if (!dto.vehicleNumber || !dto.businessMode || *dto.businessMode < 1 || *dto.businessMode > 3) {
        return false;
    }
    const auto first = dto.vehicleNumber->find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return false;
    const auto last = dto.vehicleNumber->find_last_not_of(" \t\r\n");
    vehicle.plate = dto.vehicleNumber->substr(first, last - first + 1);
    if (!fitsText(vehicle.plate, 100)) return false;
    append(vehicle, "vehicle_number", "s", vehicle.plate);
    append(vehicle, "business_mode", "i", *dto.businessMode);

    if (dto.bracketId) {
        const uint64_t bracket = *dto.bracketId;
        vehicle.bracketId = bracket;
        if (bracket) {
            append(vehicle, "bracket_id", "ull", bracket);
        } else {
            append(vehicle, "bracket_id", "nul", int(sql::DataType::BIGINT));
        }
    }
    if (dto.vehicleType) vehicle.vehicleType = *dto.vehicleType;

    struct TextColumn
    {
        oatpp::String AddVehicleDTO::*member;
        const char* column;
        size_t limit;
    };
    constexpr TextColumn TEXT_COLUMNS[] = {
        {&AddVehicleDTO::shorthand, "shorthand", 500},
        {&AddVehicleDTO::model, "model", 100},
        {&AddVehicleDTO::engineNumber, "engine_number", 100},
        {&AddVehicleDTO::vehicleRegistrationCertificateNo, "vehicle_registration_certificate_no", 100},
        {&AddVehicleDTO::remark, "remark", 500},
        {&AddVehicleDTO::drivingLicenseAttachment, "driving_license_attachment", 255},
        {&AddVehicleDTO::drivingLicenseEctypeAttachment, "driving_license_ectype_attachment", 255},
        {&AddVehicleDTO::vehicleType, "vehicle_type", 35},
        {&AddVehicleDTO::vin, "vin", 50},
        {&AddVehicleDTO::issuingOrganizations, "issuing_organizations", 255},
        {&AddVehicleDTO::gabarite, "gabarite", 100},
        {&AddVehicleDTO::vehicleEnergyType, "vehicle_energy_type", 50},
        {&AddVehicleDTO::owner, "owner", 100},
        {&AddVehicleDTO::nature, "nature", 100},
        {&AddVehicleDTO::roadTransportCertificateNumber, "road_transport_certificate_number", 255},
        {&AddVehicleDTO::roadTransportBusinessLicenseNumber, "road_transport_business_license_number", 255},
        {&AddVehicleDTO::relyEnterpriseAttachment, "rely_enterprise_attachment", 1000},
        {&AddVehicleDTO::receiveUserName, "receive_user_name", 100},
        {&AddVehicleDTO::receiveBankName, "receive_bank_name", 100},
        {&AddVehicleDTO::receiveBankNo, "receive_bank_no", 100},
    };
    for (const auto& field : TEXT_COLUMNS) {
        const auto& value = dto.*field.member;
        if (!value) continue;
        if (!fitsText(*value, field.limit)) return false;
        append(vehicle, field.column, "s", *value);
    }
    if (dto.roadTransportCertificateAttachment) {
        if (dto.roadTransportCertificateAttachment->size() > 65535) return false;
        append(vehicle, "road_transport_certificate_attachment", "s", *dto.roadTransportCertificateAttachment);
    }

    const std::pair<oatpp::String AddVehicleDTO::*, const char*> dateColumns[] = {
        {&AddVehicleDTO::vehicleAuditExpireDate, "vehicle_audit_expire_date"},
        {&AddVehicleDTO::registerDate, "register_date"},
        {&AddVehicleDTO::issueDate, "issue_date"},
        {&AddVehicleDTO::roadTransportCertificateStartDate, "road_transport_certificate_start_date"},
        {&AddVehicleDTO::roadTransportCertificateExpireDate, "road_transport_certificate_expire_date"},
        {&AddVehicleDTO::relyEnterpriseExpireDate, "rely_enterprise_expire_date"},
    };
    for (const auto& field : dateColumns) {
        const auto& value = dto.*field.first;
        if (!value || value->empty()) continue;
        if (!validDate(*value)) return false;
        append(vehicle, field.second, "s", *value);
    }

    const std::pair<oatpp::Float64 AddVehicleDTO::*, const char*> massColumns[] = {
        {&AddVehicleDTO::grossMass, "gross_mass"},
        {&AddVehicleDTO::curbWeight, "curb_weight"},
        {&AddVehicleDTO::vehicleTonnage, "vehicle_tonnage"},
        {&AddVehicleDTO::tractionWeight, "traction_weight"},
    };
    for (const auto& field : massColumns) {
        const auto& value = dto.*field.first;
        if (!value) continue;
        if (!std::isfinite(*value) || *value < 0 || *value > 9999999.99) return false;
        append(vehicle, field.second, "d", *value);
    }

    const std::pair<oatpp::Int32 AddVehicleDTO::*, const char*> areaColumns[] = {
        {&AddVehicleDTO::province, "province"},
        {&AddVehicleDTO::city, "city"},
        {&AddVehicleDTO::district, "district"},
    };
    for (const auto& field : areaColumns) {
        const auto& value = dto.*field.first;
        if (!value) continue;
        if (*value < 0) return false;
        append(vehicle, field.second, "ui", static_cast<uint32_t>(*value));
    }
    if (dto.vehiclePlateColorCode) {
        if (*dto.vehiclePlateColorCode < 0) return false;
        append(vehicle, "vehicle_plate_color_code", "i", *dto.vehiclePlateColorCode);
    }
    return true;
}
}

ResultStatus D1VehicleService::addVehicle(const AddVehicleDTO::Wrapper& dto, const PayloadDTO& payload) const
{
    VehicleWrite vehicle;
    if (!dto || !collectFields(*dto.get(), vehicle)) return RS_PARAMS_INVALID;
    const auto driverId = parseId(payload.getId());
    if (payload.getUserType() != DRIVER_USER_TYPE || payload.getEnterpriseId() == 0 || driverId == 0) {
        return RS_FORBIDDEN;
    }
    return D1VehicleDAO().insert(vehicle, payload.getEnterpriseId(), driverId);
}

ResultStatus D1VehicleService::modifyVehicle(const ModifyVehicleDTO::Wrapper& dto, const PayloadDTO& payload) const
{
    VehicleWrite vehicle;
    if (!dto || !dto->vehicleId || !collectFields(*dto.get(), vehicle)) return RS_PARAMS_INVALID;
    const auto vehicleId = *dto->vehicleId;
    if (vehicleId == 0) return RS_PARAMS_INVALID;
    const auto driverId = parseId(payload.getId());
    if (payload.getUserType() != DRIVER_USER_TYPE || payload.getEnterpriseId() == 0 || driverId == 0) {
        return RS_FORBIDDEN;
    }
    return D1VehicleDAO().update(vehicle, payload.getEnterpriseId(), driverId, vehicleId);
}
