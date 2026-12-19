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
#include "stdafx.h"
#include "VehicleController.h"
#include "Message.h"
#include "mysql/jdbc.h"
#include "service/D1LiNk/VehicleService.h"

namespace
{
template<class Operation>
VehicleResultVO::Wrapper runVehicleRequest(Operation operation)
{
    auto response = VehicleResultVO::createShared();
    try {
        response->init(operation());
    } catch (const sql::SQLException& error) {
        OATPP_LOGE("D1VehicleController", "Vehicle request failed (MySQL %d)", error.getErrorCode());
        response->init(RS_SERVER_ERROR);
    } catch (const std::exception&) {
        OATPP_LOGE("D1VehicleController", "%s", "Vehicle request failed");
        response->init(RS_SERVER_ERROR);
    }
    return response;
}
}

VehicleResultVO::Wrapper D1VehicleController::execAddVehicle(const AddVehicleDTO::Wrapper& dto,
                                                             const PayloadDTO& payload)
{
    return runVehicleRequest([&] { return D1VehicleService().addVehicle(dto, payload); });
}

StringJsonVO::Wrapper D1VehicleController::execModifyVehicle(const ModifyVehicleDTO::Wrapper& dto,
                                                               const PayloadDTO& payload)
{
    auto response = StringJsonVO::createShared();
    try {
        ResultStatus status = D1VehicleService().modifyVehicle(dto, payload);
        if (status.getCode() == RS_SUCCESS.getCode()) {
            // Modify reports success with a message payload, matching the c7 spec.
            response->success(ZH_WORDS_GETTER("vehicle.modify.success"));
        } else {
            response->init(nullptr, status);
        }
    } catch (const sql::SQLException& error) {
        OATPP_LOGE("D1VehicleController", "Modify vehicle failed (MySQL %d)", error.getErrorCode());
        response->init(nullptr, RS_SERVER_ERROR);
    } catch (const std::exception&) {
        OATPP_LOGE("D1VehicleController", "%s", "Modify vehicle failed");
        response->init(nullptr, RS_SERVER_ERROR);
    }
    return response;
}
