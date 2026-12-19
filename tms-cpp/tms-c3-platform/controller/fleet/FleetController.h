#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:49:34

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
#ifndef _FLEETCONTROLLER_H_
#define _FLEETCONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/FleetQuery.h"
#include "domain/vo/FleetVO.h"
#include "domain/dto/FleetDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("fleet.tag")

class FleetController : public oatpp::web::server::api::ApiController
{
	// Define the controller access entry
	API_ACCESS_DECLARE(FleetController);
public: // Define endpoints
	// Query all drivers
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("fleet.query-all-drivers.summary"), queryAllDrivers, DriverQuery, DriverPageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/fleet/query-all-drivers", queryAllDrivers, DriverQuery, execQueryAllDrivers(query, authObject->getPayload()));

	// Add vehicle
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.add-vehicle.summary"), addVehicle, StringJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/fleet/add-vehicle", addVehicle, BODY_DTO(VehicleAddDTO::Wrapper, dto), execAddVehicle(dto, authObject->getPayload()));

	// Remove vehicle association by its fleet item id
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.remove-vehicle.summary"), removeVehicle, BooleanJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(UInt64, "fleetItemId", ZH_WORDS_GETTER("fleet.field.fleetItemId"), 1ULL, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_DEL, "/fleet/remove-vehicle", removeVehicle, QUERY(UInt64, fleetItemId), execRemoveVehicle(fleetItemId, authObject->getPayload()));

	// Delete fleet
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.delete-fleet.summary"), deleteFleet, StringJsonVO::Wrapper, API_TAG, info->description = ZH_WORDS_GETTER("fleet.delete-fleet.description"););
	ENDPOINT(API_M_DEL, "/fleet/delete-fleet", deleteFleet,
		BODY_DTO(FleetDeleteDTO::Wrapper, dto),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request))
	{
		API_HANDLER_RESP_VO(execDeleteFleet(dto, authObject->getPayload(), request));
	}

	// Audit fleet
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.update-fleet-audit.summary"), updateFleetAudit, StringJsonVO::Wrapper, API_TAG, info->description = ZH_WORDS_GETTER("fleet.update-fleet-audit.description"););
	ENDPOINT(API_M_PUT, "/fleet/update-fleet-audit", updateFleetAudit,
		BODY_DTO(FleetAuditDTO::Wrapper, dto),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request))
	{
		API_HANDLER_RESP_VO(execUpdateFleetAudit(dto, authObject->getPayload(), request));
	}
	
	// List all vehicles of the fleet
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.list-all-vehicle.summary"), listAllVehicle, FleetVehicleJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int64, "fleetId", ZH_WORDS_GETTER("fleet.field.fleetId"), 22L, true); info->description = ZH_WORDS_GETTER("fleet.list-all-vehicle.description"););
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/fleet/list-all-vehicle", listAllVehicle, QUERY(UInt64, fleetId), execListAllVehicle(fleetId, authObject->getPayload()));

	// Query all fleets (conditions + paging)
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("fleet.query-all.summary"), queryAllFleet, FleetQuery, FleetPageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/fleet/query-all", queryAllFleet, FleetQuery, execQueryAllFleet(query));

	// Query fleet detail
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.query-one.summary"), queryOneFleet, FleetJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int64, "fleetId", ZH_WORDS_GETTER("fleet.field.fleetId"), 1L, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/fleet/query-one", queryOneFleet, QUERY(Int64, fleetId), execQueryOneFleet(fleetId));

	// Add fleet
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.add-fleet.summary"), addFleet, Uint64JsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/fleet/add-fleet", addFleet, BODY_DTO(FleetAddDTO::Wrapper, dto), execAddFleet(dto, authObject->getPayload()));

	// Modify fleet
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.mod-fleet.summary"), modFleet, StringJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/fleet/modify-fleet", modFleet, BODY_DTO(FleetDTO::Wrapper, dto), execModifyFleet(dto, authObject->getPayload()));
private: // Define endpoint execution functions
	// Query driver list
	DriverPageJsonVO::Wrapper execQueryAllDrivers(const DriverQuery::Wrapper& query, const PayloadDTO& payload);

	// Add vehicle
	StringJsonVO::Wrapper execAddVehicle(const VehicleAddDTO::Wrapper& dto, const PayloadDTO& payload);

	// Remove vehicle
	BooleanJsonVO::Wrapper execRemoveVehicle(const UInt64& fleetItemId, const PayloadDTO& payload);

	// Delete fleet
	StringJsonVO::Wrapper execDeleteFleet(const FleetDeleteDTO::Wrapper& dto, const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request);

	// Audit fleet
	StringJsonVO::Wrapper execUpdateFleetAudit(const FleetAuditDTO::Wrapper& dto, const PayloadDTO& payload, const std::shared_ptr<IncomingRequest>& request);

	// List all vehicles of the fleet
	FleetVehicleJsonVO::Wrapper execListAllVehicle(const UInt64& fleetId, const PayloadDTO& payload);

	// Query all fleets
	FleetPageJsonVO::Wrapper execQueryAllFleet(const FleetQuery::Wrapper& query);

	// Query fleet detail
	FleetJsonVO::Wrapper execQueryOneFleet(const Int64& fleetId);

	// Add fleet
	Uint64JsonVO::Wrapper execAddFleet(const FleetAddDTO::Wrapper& dto, const PayloadDTO& payload);

	// Modify fleet
	StringJsonVO::Wrapper execModifyFleet(const FleetDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FLEETCONTROLLER_H_
