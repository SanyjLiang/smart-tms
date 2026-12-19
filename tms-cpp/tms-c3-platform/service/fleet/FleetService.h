#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Lunan
 @Date: 2026/11/26 13:58:00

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
#ifndef _FLEETSERVICE_H_
#define _FLEETSERVICE_H_
#include "domain/dto/FleetDTO.h"
#include "domain/vo/FleetVO.h"
#include "domain/query/FleetQuery.h"
#include <cstdint>

/**
 * Fleet business service.
 */
class FleetService
{
public:
	// Soft delete a fleet by id
	bool deleteFleet(const FleetDeleteDTO::Wrapper& dto);

	// Audit a fleet by id
	bool auditFleet(const FleetAuditDTO::Wrapper& dto);

	// Query the fleet list with conditions and paging
	FleetPageDTO::Wrapper listAll(const FleetQuery::Wrapper& query);

	// List all vehicles of the fleet
	FleetVehicleDTO::Wrapper listAllFleetVehicle(const uint64_t& fleetId, const uint64_t& enterpriseId);

	// Query the fleet detail (base info + bank cards) by id
	FleetDetailDTO::Wrapper getById(int64_t fleetId);

	// Add one vehicle to a fleet, returns the fleet id on success
	std::string saveVehicleAddDate(const VehicleAddDTO::Wrapper& dto);

	// Remove one vehicle association by fleet item id, scoped to the current enterprise
	bool removeVehicle(uint64_t fleetItemId, uint64_t enterpriseId);

	// Add one fleet with its optional bank card, returns the fleet id on success
	std::string saveData(const FleetAddDTO::Wrapper& dto);

	// Update fleet and optional bank card information
	bool updateData(const FleetDTO::Wrapper& dto);

	// Query the driver list of a fleet with conditions and paging
	DriverPageDTO::Wrapper listdrivers(const DriverQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif // !_FLEETSERVICE_H_
