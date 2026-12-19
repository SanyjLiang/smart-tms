#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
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
#ifndef _CAROUCELCONTROLLER_H_
#define _CAROUCELCONTROLLER_H_
#include "domain/query/home/caroucelQuery.h"
#include "domain/vo/home/caroucelVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("caroucel.tag")

class caroucelController : public oatpp::web::server::api::ApiController
{
	// Define the controller access entry
	API_ACCESS_DECLARE(caroucelController);
public: // Define endpoints
	// Query all carousel images (with Swagger description)
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("caroucel.query-all.summary"),
		queryAllCaroucel,
		caroucelListJsonVO::Wrapper,
		API_TAG,
		API_DEF_QUERY_PARAM_BUILD(caroucelQuery);
		info->description = ZH_WORDS_GETTER("caroucel.query-all.description"););
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/home/query-all", queryAllCaroucel, caroucelQuery, execQueryAll(query,authObject->getPayload()));

private: // Define endpoint execution functions
	// Query all carousel images
	caroucelListJsonVO::Wrapper execQueryAll(const caroucelQuery::Wrapper& query,const PayloadDTO&payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_CAROUCELCONTROLLER_H_
