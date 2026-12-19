/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/19

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/

#pragma once
#ifndef _HOME_CONTROLLER_
#define _HOME_CONTROLLER_
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/home/HomeVO.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("home.tag")

class HomeController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(HomeController);
public:
	// c8 path: GET /app/common/home/query-all
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("home.query-all.summary"), queryAll, BannerListJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int32, "type", ZH_WORDS_GETTER("home.field.type"), v_int32(1), false););
	ENDPOINT(API_M_GET, "/app/common/home/query-all", queryAll,
		QUERY(Int32, type, "type", v_int32(1)),
		REQUEST(std::shared_ptr<IncomingRequest>, request),
		API_HANDLER_AUTH_PARAME) {
		API_HANDLER_RESP_VO(execQueryAll(authObject->getPayload(), type, request));
	}
private:
	BannerListJsonVO::Wrapper execQueryAll(const PayloadDTO& payload, const oatpp::Int32& type,
		const std::shared_ptr<IncomingRequest>& request);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_HOME_CONTROLLER_
