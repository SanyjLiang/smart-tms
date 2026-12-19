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
#ifndef TMS_C6_VEHICLE_CONTROLLER_H
#define TMS_C6_VEHICLE_CONTROLLER_H

#include "domain/dto/D1LiNk/AddVehicleDTO.h"
#include "domain/dto/D1LiNk/ModifyVehicleDTO.h"
#include "domain/vo/D1LiNk/VehicleResultVO.h"
#include "domain/vo/BaseJsonVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("vehicle.tag")

class D1VehicleController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(D1VehicleController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("vehicle.add.summary"), addVehicle, VehicleResultVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("vehicle.stage-note");
        info->addConsumes<AddVehicleDTO::Wrapper>("application/json").addExample("default", AddVehicleDTO::createExample());
        info->addResponse<VehicleResultVO::Wrapper>(Status::CODE_200, "application/json").addExample("default", VehicleResultVO::createShared());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/vehicle/add-vehicle", addVehicle,
        BODY_DTO(AddVehicleDTO::Wrapper, dto), execAddVehicle(dto, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("vehicle.modify.summary"), modifyVehicle, StringJsonVO::Wrapper, API_TAG,
        info->description = ZH_WORDS_GETTER("vehicle.stage-note");
        info->addConsumes<ModifyVehicleDTO::Wrapper>("application/json").addExample("default", ModifyVehicleDTO::createExample());
        info->addResponse<StringJsonVO::Wrapper>(Status::CODE_200, "application/json").addExample("default", StringJsonVO::createShared());
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/vehicle/modify-vehicle", modifyVehicle,
        BODY_DTO(ModifyVehicleDTO::Wrapper, dto), execModifyVehicle(dto, authObject->getPayload()));

private:
    VehicleResultVO::Wrapper execAddVehicle(const AddVehicleDTO::Wrapper& dto, const PayloadDTO& payload);
    StringJsonVO::Wrapper execModifyVehicle(const ModifyVehicleDTO::Wrapper& dto, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // TMS_C6_VEHICLE_CONTROLLER_H
