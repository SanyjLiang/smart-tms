/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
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
#include "VehicleDetailDAO.h"
#include "dao/PlatformDatabase.h"
#include "dao/PlatformRow.h"
#include <sstream>

namespace {
oatpp::List<VehicleFileReferenceDTO::Wrapper> readFiles(sql::ResultSet& row, const char* column)
{
    auto files = oatpp::List<VehicleFileReferenceDTO::Wrapper>::createShared();
    if (!row.isNull(column)) {
        std::istringstream keys(row.getString(column).asStdString());
        std::string key;
        while (std::getline(keys, key, ',')) {
            if (key.empty()) continue;
            auto file = VehicleFileReferenceDTO::createShared();
            file->fileKey = key;
            files->push_back(file);
        }
    }
    return files;
}
} // namespace

VehicleDetailDTO::Wrapper VehicleDetailDAO::selectById(int64_t vehicleId, int64_t enterpriseId)
{
    using namespace platformdb;
    platformdb::Connection db;
    db.begin();
    auto rows = db.query(
        "SELECT v.*,e.enterprise_name,m.actual_name AS manager_name,b.bracket_no FROM t_vehicle v"
        " LEFT JOIN t_oa_enterprise e ON e.enterprise_id=v.enterprise_id"
        " LEFT JOIN t_employee m ON m.employee_id=v.manager_id AND m.enterprise_id=v.enterprise_id AND m.deleted_flag=0"
        " LEFT JOIN t_bracket b ON b.bracket_id=v.bracket_id AND b.enterprise_id=v.enterprise_id AND b.deleted_flag=0"
        " WHERE v.vehicle_id=? AND v.enterprise_id=? AND v.deleted_flag=0", {vehicleId, enterpriseId});
    auto& row = *rows.result;
    if (!row.next()) return nullptr;
    auto dto = VehicleDetailDTO::createShared();
    dto->vehicleId = readInt64(row, "vehicle_id");
    dto->enterpriseName = readString(row, "enterprise_name");
    dto->managerName = readString(row, "manager_name");
    dto->createUserName = readString(row, "create_user_name");
    dto->createTime = readString(row, "create_time");
    dto->auditStatus = readInt32(row, "audit_status");
    dto->disabledFlag = readBoolean(row, "disabled_flag");
    dto->shorthand = readString(row, "shorthand");
    dto->province = readUInt32(row, "province");
    dto->provinceName = readString(row, "province_name");
    dto->city = readUInt32(row, "city");
    dto->cityName = readString(row, "city_name");
    dto->district = readUInt32(row, "district");
    dto->districtName = readString(row, "district_name");
    dto->vehicleNumber = readString(row, "vehicle_number");
    dto->vehiclePlateColorCode = readInt32(row, "vehicle_plate_color_code");
    dto->vehicleType = readString(row, "vehicle_type");
    dto->grossMass = readFloat64(row, "gross_mass");
    dto->vehicleTonnage = readFloat64(row, "vehicle_tonnage");
    dto->curbWeight = readFloat64(row, "curb_weight");
    dto->tractionWeight = readFloat64(row, "traction_weight");
    dto->gabarite = readString(row, "gabarite");
    dto->owner = readString(row, "owner");
    dto->ownerType = readInt32(row, "owner_type");
    dto->vin = readString(row, "vin");
    dto->licenseNo = readString(row, "license_no");
    dto->vehicleEnergyType = readString(row, "vehicle_energy_type");
    dto->engineNumber = readString(row, "engine_number");
    dto->vehicleRegistrationCertificateNo = readString(row, "vehicle_registration_certificate_no");
    dto->businessMode = readInt32(row, "business_mode");
    dto->bracketId = readInt64(row, "bracket_id");
    dto->bracketNo = readString(row, "bracket_no");
    dto->model = readString(row, "model");
    dto->nature = readString(row, "nature");
    dto->issuingOrganizations = readString(row, "issuing_organizations");
    dto->registerDate = readString(row, "register_date");
    dto->issueDate = readString(row, "issue_date");
    dto->expireDate = readString(row, "expire_date");
    dto->drivingLicenseAttachment = readFiles(row, "driving_license_attachment");
    dto->drivingLicenseEctypeAttachment = readFiles(row, "driving_license_ectype_attachment");
    dto->roadTransportCertificateAttachment = readFiles(row, "road_transport_certificate_attachment");
    dto->relyEnterpriseAttachment = readFiles(row, "rely_enterprise_attachment");
    dto->relyEnterpriseBusinessLicenseAttachment = readFiles(row, "rely_enterprise_business_license_attachment");
    dto->relyEnterpriseRoadTransportBusinessLicenseAttachment = readFiles(row, "rely_enterprise_road_transport_business_license_attachment");
    dto->roadTransportCertificateNumber = readString(row, "road_transport_certificate_number");
    dto->roadTransportBusinessLicenseNumber = readString(row, "road_transport_business_license_number");
    dto->roadTransportCertificateStartDate = readString(row, "road_transport_certificate_start_date");
    dto->roadTransportCertificateExpireDate = readString(row, "road_transport_certificate_expire_date");
    dto->vehicleAuditExpireDate = readString(row, "vehicle_audit_expire_date");
    dto->relyEnterpriseName = readString(row, "rely_enterprise_name");
    dto->relyEnterpriseExpireDate = readString(row, "rely_enterprise_expire_date");
    dto->relyEnterpriseUnifiedSocialCreditCode = readString(row, "rely_enterprise_unified_social_credit_code");
    dto->relyEnterpriseRoadTransportBusinessLicenseNumber = readString(row, "rely_enterprise_road_transport_business_license_number");
    dto->relyEnterpriseRoadTransportBusinessLicenseIssueDate = readString(row, "rely_enterprise_road_transport_business_license_issue_date");
    dto->relyEnterpriseRoadTransportBusinessLicenseExpireDate = readString(row, "rely_enterprise_road_transport_business_license_expire_date");
    dto->managerId = readInt64(row, "manager_id");
    dto->receiveUserName = readString(row, "receive_user_name");
    dto->receiveBankName = readString(row, "receive_bank_name");
    dto->receiveBankNo = readString(row, "receive_bank_no");
    dto->auditRemark = readString(row, "audit_remark");
    dto->remark = readString(row, "remark");
    dto->driverVehicleList = oatpp::List<DriverVehicleDTO::Wrapper>::createShared();
    auto drivers = db.query("SELECT d.driver_id,d.driver_name FROM t_driver_vehicle dv JOIN t_driver d ON d.driver_id=dv.driver_id"
                            " WHERE dv.vehicle_id=? AND d.enterprise_id=? AND d.deleted_flag=0 ORDER BY dv.driver_vehicle_id", {vehicleId, enterpriseId});
    while (drivers.result->next()) {
        auto link = DriverVehicleDTO::createShared();
        link->driverId = drivers.result->getInt64("driver_id");
        link->driverName = readString(*drivers.result, "driver_name");
        link->vehicleId = vehicleId;
        link->vehicleNumber = dto->vehicleNumber;
        dto->driverVehicleList->push_back(link);
    }
    db.commit();
    return dto;
}
