#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 14:20:00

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
#ifndef _DELETE_VEHICLE_CONTROLLER_
#define _DELETE_VEHICLE_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/yirihuaqi/DeleteVehicleDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("vehicle.tag")

/**
 * Delete vehicle controller.
 */
class DeleteVehicleController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DeleteVehicleController);
public:
	// Delete vehicle by ids (soft delete)
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("delete_vehicle.summary"), removeVehicle, NoDataJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_DEL, "/vehicle/remove-vehicle", removeVehicle, BODY_DTO(DeleteVehicleDTO::Wrapper, dto), execRemoveVehicle(dto, authObject->getPayload()));

private:
	NoDataJsonVO::Wrapper execRemoveVehicle(const DeleteVehicleDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_DELETE_VEHICLE_CONTROLLER_
