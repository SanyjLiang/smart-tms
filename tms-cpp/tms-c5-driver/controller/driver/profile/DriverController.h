#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yiqi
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
#ifndef _DRIVER_CONTROLLER_H_
#define _DRIVER_CONTROLLER_H_

#include "domain/dto/driver/profile/DriverDTO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/driver/profile/DriverVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver.tag")

class DriverController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DriverController);
public:
	// Get the current driver profile
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver.query.summary"), queryDriver,
		DriverJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/app/platform/driver/query-one", queryDriver,
		executeQueryDriver(authObject->getPayload()));

	// Update the current driver profile
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver.update.summary"), updateDriver,
		DriverJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/platform/driver/modify-driver", updateDriver,
		BODY_DTO(DriverUpdateDTO::Wrapper, dto),
		executeUpdateDriver(dto, authObject->getPayload()));

private:
	DriverJsonVO::Wrapper executeQueryDriver(const PayloadDTO& authPayload);
	DriverJsonVO::Wrapper executeUpdateDriver(const DriverUpdateDTO::Wrapper& dto, const PayloadDTO& authPayload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_DRIVER_CONTROLLER_H_
