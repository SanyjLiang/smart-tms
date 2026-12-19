#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/25 23:16:00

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
#ifndef _NAME_SELECTION_CONTROLLER_
#define _NAME_SELECTION_CONTROLLER_

#include "domain/query/selection/DriverNameQuery.h"
#include "domain/query/selection/ShipperNameQuery.h"
#include "domain/vo/selection/DriverNamePageVO.h"
#include "domain/vo/selection/ShipperNamePageVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("selection.tag")

/**
 * Controller for paginated shipper and driver name selection.
 */
class NameSelectionController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(NameSelectionController);

public:
	// Endpoint metadata for paginated shipper name list
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("selection.shipper"), queryShipperNames,
		ShipperNamePageVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(ShipperNameQuery);
		info->queryParams["pageIndex"].description = ZH_WORDS_GETTER("selection.page-index");
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].description = ZH_WORDS_GETTER("selection.page-size");
		info->queryParams["pageSize"].required = false;

		auto& resp = info->responses.at(Status::CODE_200);
		resp.addExample("success", makeShipperSuccessExample());
		info->addResponse<ShipperNamePageVO::Wrapper>(Status::CODE_400, "application/json")
			.addExample("params-invalid", makeShipperErrorResponse(ZH_WORDS_GETTER("selection.error.pagination")));
		info->addResponse<ShipperNamePageVO::Wrapper>(Status::CODE_401, "application/json")
			.addExample("unauthorized", makeShipperErrorResponse(
				ZH_WORDS_GETTER("selection.error.enterprise-required"),
				RS_UNAUTHORIZED.getCode()));
	);

	// Endpoint handler for paginated shipper name list
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET, "/app/common/data-selection/query-shipper", queryShipperNames,
		QUERIES(QueryParams, queryParams),
		const auto response = authObject
			? handleQueryShipperNames(queryParams, authObject->getPayload())
			: makeShipperErrorResponse(
				ZH_WORDS_GETTER("selection.error.enterprise-required"),
				RS_UNAUTHORIZED.getCode());
		const auto& status = response->code == RS_PARAMS_INVALID.getCode()
			? Status::CODE_400
			: (response->code == RS_UNAUTHORIZED.getCode() ? Status::CODE_401 : Status::CODE_200);
		return createDtoResponse(status, response);
	);

	// Endpoint metadata for paginated driver name list
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("selection.driver"), queryDriverNames,
		DriverNamePageVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(DriverNameQuery);
		info->queryParams["pageIndex"].description = ZH_WORDS_GETTER("selection.page-index");
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].description = ZH_WORDS_GETTER("selection.page-size");
		info->queryParams["pageSize"].required = false;

		auto& resp = info->responses.at(Status::CODE_200);
		resp.addExample("success", makeDriverSuccessExample());
		info->addResponse<DriverNamePageVO::Wrapper>(Status::CODE_400, "application/json")
			.addExample("params-invalid", makeDriverErrorResponse(ZH_WORDS_GETTER("selection.error.pagination")));
		info->addResponse<DriverNamePageVO::Wrapper>(Status::CODE_401, "application/json")
			.addExample("unauthorized", makeDriverErrorResponse(
				ZH_WORDS_GETTER("selection.error.enterprise-required"),
				RS_UNAUTHORIZED.getCode()));
	);

	// Endpoint handler for paginated driver name list
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET, "/app/common/data-selection/query-driver", queryDriverNames,
		QUERIES(QueryParams, queryParams),
		const auto response = authObject
			? handleQueryDriverNames(queryParams, authObject->getPayload())
			: makeDriverErrorResponse(
				ZH_WORDS_GETTER("selection.error.enterprise-required"),
				RS_UNAUTHORIZED.getCode());
		const auto& status = response->code == RS_PARAMS_INVALID.getCode()
			? Status::CODE_400
			: (response->code == RS_UNAUTHORIZED.getCode() ? Status::CODE_401 : Status::CODE_200);
		return createDtoResponse(status, response);
	);

private:
	static ShipperNamePageVO::Wrapper makeShipperSuccessExample();
	static DriverNamePageVO::Wrapper makeDriverSuccessExample();
	static ShipperNamePageVO::Wrapper makeShipperErrorResponse(
		const std::string& message, int code = RS_PARAMS_INVALID.getCode());
	static DriverNamePageVO::Wrapper makeDriverErrorResponse(
		const std::string& message, int code = RS_PARAMS_INVALID.getCode());
	static ShipperNamePageVO::Wrapper handleQueryShipperNames(
		const QueryParams& queryParams, const PayloadDTO& payload);
	static DriverNamePageVO::Wrapper handleQueryDriverNames(
		const QueryParams& queryParams, const PayloadDTO& payload);
	static ShipperNamePageVO::Wrapper execQueryShipperNames(
		const ShipperNameQuery::Wrapper& query, const PayloadDTO& payload);
	static DriverNamePageVO::Wrapper execQueryDriverNames(
		const DriverNameQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_NAME_SELECTION_CONTROLLER_
