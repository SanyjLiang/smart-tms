#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xingen
 @Date: 2026/11/29 16:45:00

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
#ifndef HOME_CAROUSEL_LIST_CONTROLLER_H
#define HOME_CAROUSEL_LIST_CONTROLLER_H

#include "domain/query/home/CarouselListQuery.h"
#include "domain/vo/home/CarouselListVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("home.tag")

/**
 * Controller for mobile home carousel banner list.
 */
class CarouselListController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CarouselListController);

public:
	// Endpoint metadata for carousel list query
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("home.carousel-list.summary"), queryCarouselList,
		CarouselListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(CarouselListQuery);
		info->queryParams["type"].required = false;
		info->queryParams["type"].addExample("driver", oatpp::Int32(CarouselListQuery::DRIVER_TYPE));

		auto& resp = info->responses.at(Status::CODE_200);
		resp.addExample("platform", makeExampleResponse(CarouselListQuery::PLATFORM_TYPE));
		resp.addExample("driver", makeExampleResponse(CarouselListQuery::DRIVER_TYPE));
		resp.addExample("params-invalid", makeErrorResponse(ZH_WORDS_GETTER("home.error.carousel-type")));
		info->addResponse<CarouselListJsonVO::Wrapper>(Status::CODE_401, "application/json")
			.addExample("unauthorized", makeErrorResponse(
				ZH_WORDS_GETTER("selection.error.enterprise-required"),
				RS_UNAUTHORIZED.getCode()));
	);

	// Endpoint handler for carousel list query
	API_HANDLER_ENDPOINT_OPTION_AUTH(
		API_M_GET, "/app/common/home/query-all", queryCarouselList,
		QUERIES(QueryParams, queryParams),
		const auto response = authObject
			? handleQueryCarouselList(queryParams, authObject->getPayload())
			: makeErrorResponse(
				ZH_WORDS_GETTER("selection.error.enterprise-required"),
				RS_UNAUTHORIZED.getCode());
		const auto& status = response->code == RS_UNAUTHORIZED.getCode()
			? Status::CODE_401 : Status::CODE_200;
		return createDtoResponse(status, response);
	);

private:
	static CarouselListJsonVO::Wrapper makeExampleResponse(v_int32 type);
	static CarouselListJsonVO::Wrapper makeErrorResponse(
		const std::string& message, int code = RS_PARAMS_INVALID.getCode());
	static CarouselListJsonVO::Wrapper handleQueryCarouselList(
		const QueryParams& queryParams, const PayloadDTO& payload);
	static CarouselListJsonVO::Wrapper execQueryCarouselList(
		const CarouselListQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // HOME_CAROUSEL_LIST_CONTROLLER_H
