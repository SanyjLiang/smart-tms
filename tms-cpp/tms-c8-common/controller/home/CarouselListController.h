#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 14:25:00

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
#ifndef _CAROUSEL_LIST_CONTROLLER_H_
#define _CAROUSEL_LIST_CONTROLLER_H_

#include "domain/query/home/CarouselListQuery.h"
#include "domain/vo/home/CarouselListVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("home.tag")

/**
 * Home page interfaces of the mobile common side.
 * Only the interface contract is defined here; the exec method still returns
 * stub data and the service layer will replace it.
 */
class CarouselListController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CarouselListController);

public:
	// 1.1 Describe the carousel list interface
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("home.query-all.summary"), queryCarouselList,
		CarouselListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(CarouselListQuery);
		info->responses.at(Status::CODE_200).addExample(
			"success", execQueryCarouselList(CarouselListQuery::createShared())););

	// 1.2 Bind the carousel list interface
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/app/common/home/query-all", queryCarouselList,
		CarouselListQuery, execQueryCarouselList(query));

private:
	// Execute the carousel list query
	CarouselListJsonVO::Wrapper execQueryCarouselList(const CarouselListQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_CAROUSEL_LIST_CONTROLLER_H_
