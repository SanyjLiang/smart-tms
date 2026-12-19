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
#include "stdafx.h"
#include <memory>
#include <string>
#include "VehicleService.h"
#include "../../dao/zhufu/VehicleDAO.h"

namespace
{
	// The VehicleDO carries bigint ids as strings, the DTO exposes Int64.
	std::int64_t toInt64(const std::string& value)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			return std::stoll(value);
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}
}

GetVehicleListPageDTO::Wrapper VehicleService::queryVehicleList(const GetVehicleListQuery::Wrapper& query, uint64_t enterpriseId)
{
	// Total record count.
	auto pages = GetVehicleListPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	VehicleDAO dao;
	uint64_t total = dao.count(query, enterpriseId);
	if (total <= 0)
	{
		return pages;
	}

	// Page data.
	pages->total = total;
	pages->calcPages();
	std::list<VehicleViewDO> rows = dao.selectWithPage(query, enterpriseId);

	// Related drivers: one batch query for this page only (no N+1).
	std::list<std::int64_t> vehicleIds;
	for (auto& row : rows)
	{
		vehicleIds.push_back(row.getVehicleId());
	}
	auto driverMap = dao.selectDrivers(vehicleIds);

	// ViewDO -> DTO.
	for (auto& row : rows)
	{
		auto dto = GetVehicleListDTO::createShared();
		dto->vehicle_id = row.getVehicleId();
		dto->vehicle_number = row.getVehicleNumber();
		dto->trailer_plate_no = row.getTrailerPlateNo();
		dto->vehicle_type = row.getVehicleType();
		dto->owner = row.getOwner();
		dto->audit_status = row.getAuditStatus();

		auto drivers = oatpp::List<oatpp::String>::createShared();
		auto it = driverMap.find(row.getVehicleId());
		if (it != driverMap.end())
		{
			for (auto& driverName : it->second)
			{
				drivers->push_back(driverName);
			}
		}
		dto->drivers = drivers;

		pages->addData(dto);
	}
	return pages;
}

GetVehicleDetailDTO::Wrapper VehicleService::queryVehicleDetail(std::int64_t vehicleId, uint64_t enterpriseId)
{
	VehicleDAO dao;
	auto entity = dao.selectById(vehicleId, enterpriseId);
	if (!entity)
	{
		return nullptr;
	}

	auto dto = GetVehicleDetailDTO::createShared();
	// basic info
	dto->vehicle_id = toInt64(entity->getVehicleId());
	dto->vehicle_number = entity->getVehicleNumber();
	dto->business_mode = entity->getBusinessMode();
	dto->audit_status = entity->getAuditStatus();
	dto->shorthand = entity->getShorthand();
	dto->vehicle_audit_expire_date = entity->getVehicleAuditExpireDate();
	dto->manager_id = toInt64(entity->getManagerId());
	// manager name is joined from t_employee by manager_id
	std::int64_t managerId = toInt64(entity->getManagerId());
	dto->manager_name = managerId > 0 ? dao.selectManagerName(managerId) : std::string();
	dto->model = entity->getModel();
	dto->engine_number = entity->getEngineNumber();
	dto->vehicle_registration_certificate_no = entity->getVehicleRegistrationCertificateNo();
	dto->create_user_name = entity->getCreateUserName();
	dto->create_time = entity->getCreateTime();
	dto->remark = entity->getRemark();

	// driving license
	dto->vehicle_plate_color_code = entity->getVehiclePlateColorCode();
	dto->vehicle_type = entity->getVehicleType();
	dto->vin = entity->getVin();
	dto->owner = entity->getOwner();
	dto->nature = entity->getNature();
	dto->issuing_organizations = entity->getIssuingOrganizations();
	dto->register_date = entity->getRegisterDate();
	dto->issue_date = entity->getIssueDate();
	dto->gross_mass = entity->getGrossMass();
	dto->vehicle_tonnage = entity->getVehicleTonnage();
	dto->gabarite = entity->getGabarite();
	dto->vehicle_energy_type = entity->getVehicleEnergyType();
	dto->driving_license_attachment = entity->getDrivingLicenseAttachment();
	dto->driving_license_ectype_attachment = entity->getDrivingLicenseEctypeAttachment();

	// road transport certificate
	dto->road_transport_certificate_number = entity->getRoadTransportCertificateNumber();
	dto->road_transport_business_license_number = entity->getRoadTransportBusinessLicenseNumber();
	dto->road_transport_certificate_start_date = entity->getRoadTransportCertificateStartDate();
	dto->road_transport_certificate_expire_date = entity->getRoadTransportCertificateExpireDate();
	dto->road_transport_certificate_attachment = entity->getRoadTransportCertificateAttachment();

	// attached enterprise
	dto->rely_enterprise_expire_date = entity->getRelyEnterpriseExpireDate();
	dto->rely_enterprise_attachment = entity->getRelyEnterpriseAttachment();

	// vehicle owner
	dto->receive_user_name = entity->getReceiveUserName();
	dto->receive_bank_name = entity->getReceiveBankName();
	dto->receive_bank_no = entity->getReceiveBankNo();

	// trailer plate number: joined through bracket_id
	std::int64_t bracketId = toInt64(entity->getBracketId());
	if (bracketId > 0)
	{
		dto->trailer_plate_no = dao.selectTrailerPlateNo(bracketId);
	}

	// related drivers
	auto drivers = oatpp::List<oatpp::String>::createShared();
	auto driverMap = dao.selectDrivers({ vehicleId });
	auto it = driverMap.find(vehicleId);
	if (it != driverMap.end())
	{
		for (auto& driverName : it->second)
		{
			drivers->push_back(driverName);
		}
	}
	dto->drivers = drivers;

	return dto;
}
