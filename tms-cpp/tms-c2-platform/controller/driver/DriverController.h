#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/24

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

#include "domain/dto/driver/DriverDTO.h"
#include "domain/query/driver/DriverQuery.h"
#include "domain/vo/driver/DriverVO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/NoDataJsonVO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver.tag")

class DriverController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DriverController);

public:
	// Query driver list with filters and pagination.
	ENDPOINT_INFO(queryAllDriver)
	{
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("driver.list.summary") , DriverPageVO::Wrapper , API_TAG);
		info->description = ZH_WORDS_GETTER("driver.list.description");
		API_DEF_QUERY_PARAM_BUILD(DriverQuery);
		info->responses.at(Status::CODE_200).addExample("success", createDriverListExample());
	}
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/driver/query-all", queryAllDriver,
		QUERIES(QueryParams, params), return execQueryAll(params, authObject->getPayload()););

	// Query driver detail.
	ENDPOINT_INFO(queryDriverById)
	{
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("driver.detail.summary") , DriverDetailVO::Wrapper , API_TAG);
		info->description = ZH_WORDS_GETTER("driver.detail.description");
		auto& driverId = info->queryParams["driverId"];
		driverId.description = ZH_WORDS_GETTER("driver.field.driver-id");
		driverId.required = true;
		driverId.addExample("example" , oatpp::Int64(1001));
		info->responses.at(Status::CODE_200).addExample("success", createDriverDetailExample());
	}
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/driver/query-by-id", queryDriverById,
		QUERY(oatpp::String, driverId), return execQueryById(driverId, authObject->getPayload()););

	// Add a driver.
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("driver.add.summary") , addDriver ,
		NoDataJsonVO::Wrapper , API_TAG ,
		info->description = ZH_WORDS_GETTER("driver.add.description");
		info->body.name = "dto";
		info->body.required = true;
		info->body.type = DriverAddDTO::Wrapper::Class::getType();
		info->bodyContentType = "application/json";
		info->body.addExample("example" , createAddDriverExample());
		info->responses.at(Status::CODE_200).addExample("success" , createAddDriverSuccessResponse());
	);
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_POST , "/driver/add-driver" , addDriver ,
		REQUEST(std::shared_ptr<IncomingRequest> , request) ,
		return handleAddDriver(request , authObject->getPayload());
	);

	// Modify driver.
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("driver.mod-driver.summary") ,
		modDriver ,
		Int64JsonVO::Wrapper ,
		API_TAG
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_PUT ,
		"/driver" ,
		modDriver ,
		BODY_DTO(DriverDTO::Wrapper , dto) ,
		executeModify(dto , authObject->getPayload())
	);

	// Remove driver.
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("driver.del-driver.summary") ,
		delDriver ,
		Int64JsonVO::Wrapper ,
		API_TAG ,
		auto& driverId = info->queryParams["driverId"];
		driverId.description = ZH_WORDS_GETTER("driver.field.driver-id");
		driverId.required = true;
		driverId.addExample("example", Int64(1));
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_DEL ,
		"/driver" ,
		delDriver ,
		QUERY(Int64 , driverId) ,
		executeRemove(driverId , authObject->getPayload())
	);

	// Audit driver.
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("driver.audit-driver.summary") ,
		auditDriver ,
		Int64JsonVO::Wrapper ,
		API_TAG
	);
	API_HANDLER_ENDPOINT_AUTH(
		API_M_POST ,
		"/driver/audit" ,
		auditDriver ,
		BODY_DTO(DriverAuditDTO::Wrapper , dto) ,
		executeAudit(dto , authObject->getPayload())
	);

private:
	static DriverPageVO::Wrapper createDriverListExample();
	static DriverDetailVO::Wrapper createDriverDetailExample();
	std::shared_ptr<OutgoingResponse> execQueryAll(const QueryParams& params, const PayloadDTO& actor);
	std::shared_ptr<OutgoingResponse> execQueryById(const oatpp::String& driverId, const PayloadDTO& actor);

	// Parse the request, verify the employee role and form, then build the response.
	std::shared_ptr<OutgoingResponse> handleAddDriver(
		const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload);

	// Build the Swagger request example.
	static DriverAddDTO::Wrapper createAddDriverExample();

	// Return the unified success status and message for frontend integration.
	static NoDataJsonVO::Wrapper createAddDriverSuccessResponse();

	Int64JsonVO::Wrapper executeModify(const DriverDTO::Wrapper& dto ,const PayloadDTO& payload);

	Int64JsonVO::Wrapper executeRemove(const Int64& driverId ,const PayloadDTO& payload);

	Int64JsonVO::Wrapper executeAudit(const DriverAuditDTO::Wrapper& dto ,const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DRIVER_CONTROLLER_H_
