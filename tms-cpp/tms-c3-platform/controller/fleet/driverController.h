#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: juanbai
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
#ifndef _DRIVER_CONTROLLER_
#define _DRIVER_CONTROLLER_

#include "domain/dto/fleet/FleetDriverAddDTO.h"
#include "domain/do/DriverDO.h"
#include "domain/do/DriverEnterpriseDO.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("fleet.tag")
#define API_HANDLER_ENDPOINT_PATH_BODY_AUTH(_M_, _P_, _F_, _P1_, _P2_, _E_) \
ENDPOINT(_M_, _P_, _F_, _P1_, _P2_, API_HANDLER_AUTH_PARAME) { \
	API_HANDLER_RESP_VO(_E_);\
}
#define API_HANDLER_ENDPOINT_PATH_PATH_AUTH(_M_, _P_, _F_, _P1_, _P2_, _E_) \
ENDPOINT(_M_, _P_, _F_, _P1_, _P2_, API_HANDLER_AUTH_PARAME) { \
	API_HANDLER_RESP_VO(_E_);\
}

/**
 * Controller of the fleet driver interfaces.
 */
class DriverController : public oatpp::web::server::api::ApiController {
	API_ACCESS_DECLARE(DriverController);

public:
	// Add driver
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.add-driver.summary"), addDriver, Int64JsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_PATH_BODY_AUTH(API_M_POST, "/fleet/{fleetId}/driver", addDriver,PATH(UInt64, fleetId), BODY_DTO(FleetDriverAddDTO::Wrapper, Pdto), execAddDriver(fleetId, Pdto, authObject->getPayload()));	// wrapper 2 parameter
																							// ↑声明：把 {fleetId} 这段转成 Int64，变量名叫 fleetId
	//// Remove driver
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("fleet.del-driver.summary"), delDriver, BooleanJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_PATH_PATH_AUTH(API_M_DEL, "/fleet/{fleetId}/driver/{driverId}", delDriver, PATH(UInt64, fleetId), PATH(UInt64, driverId), execRemoveDriver(fleetId, driverId, authObject->getPayload()));	// wrapper 2 parameter
private:
	Int64JsonVO::Wrapper execAddDriver(const UInt64& fleetId, const FleetDriverAddDTO::Wrapper Pdto, const PayloadDTO& payload);
	BooleanJsonVO::Wrapper execRemoveDriver(const UInt64& fleetId, const UInt64& driverId, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // _DRIVER_CONTROLLER_
