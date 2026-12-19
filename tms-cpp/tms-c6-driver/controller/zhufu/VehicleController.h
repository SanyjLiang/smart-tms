#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/11/21 10:00:00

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
#ifndef _VEHICLE_CONTROLLER_
#define _VEHICLE_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/zhufu/GetVehicleListQuery.h"
#include "domain/vo/zhufu/GetVehicleListVO.h"
#include "domain/vo/zhufu/GetVehicleDetailVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("vehicle.tag")

/**
 * �����ӿڣ��б� / ���飩
 */
class VehicleController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(VehicleController);
public:
	// * list: GET /vehicle/query-all?pageIndex=1&pageSize=10&keyword=&...
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(
		ZH_WORDS_GETTER("vehicle.query-all.summary"),
		queryVehicleList, GetVehicleListQuery, GetVehicleListPageJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/vehicle/query-all", queryVehicleList, GetVehicleListQuery,
		execQueryVehicleList(query, authObject->getPayload()));

	// * detail: GET /vehicle/query-by-id?vehicleId=1
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("vehicle.query-one.summary"), queryVehicleDetail, GetVehicleDetailJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "vehicleId", ZH_WORDS_GETTER("vehicle.field.vehicle_id"), "9001", true);
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_GET, "/vehicle/query-by-id", queryVehicleDetail, QUERY(String, vehicleId),
		execQueryVehicleDetail(vehicleId, authObject->getPayload()));

private:
	// * list: restricted to the enterprise carried by the token
	GetVehicleListPageJsonVO::Wrapper execQueryVehicleList(const GetVehicleListQuery::Wrapper& query, const PayloadDTO& payload);
	// * detail: restricted to the enterprise carried by the token
	GetVehicleDetailJsonVO::Wrapper execQueryVehicleDetail(const String& vehicleId, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_VEHICLE_CONTROLLER_
