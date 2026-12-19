#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: PiPi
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
#ifndef _DRIVER_WAYBILL_CONTROLLER_
#define _DRIVER_WAYBILL_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/driver/waybill/DriverWaybillQuery.h"
#include "domain/dto/driver/waybill/DriverWaybillDTO.h"
#include "domain/vo/driver/waybill/DriverWaybillVO.h"
#include "domain/dto/PayloadDTO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("driver-waybill.tag")
/**
 * Controller of the driver waybill list interface (condition + paging).
 *
 * The driver id is forced by the login identity: the controller reads
 * it from the authorization payload and the dao layer always filters
 * t_waybill by that driver id, the client can not pass it.
 */
class DriverWaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DriverWaybillController);
public:
	// Get the waybill list of the current driver
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("driver-waybill.query-all.summary"), listDriverWaybills,
		DriverWaybillPageJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(DriverWaybillQuery);
		info->description = ZH_WORDS_GETTER("driver-waybill.query-all.description");
		info->queryParams["keyword"].addExample("default", oatpp::String("TYD20261022"));
		info->queryParams["waybillStatus"].addExample("default", Int32(20));
		info->queryParams["expenseStatus"].addExample("default", Int32(1));
		// The page parameters have initial values in PageQuery, so they are not required.
		// Their examples are generated from those initial values automatically,
		// adding another "default" example here would produce a duplicated key in the OAS document.
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/waybill/query-all", listDriverWaybills,
		DriverWaybillQuery, execDriverWaybills(query, authObject->getPayload()));
private:
	DriverWaybillPageJsonVO::Wrapper execDriverWaybills(const DriverWaybillQuery::Wrapper& query, const PayloadDTO& authPayload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_DRIVER_WAYBILL_CONTROLLER_
