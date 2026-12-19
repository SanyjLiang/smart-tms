#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#ifndef _RE_WAYBILL_CONTROLLER_
#define _RE_WAYBILL_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Load / unload controller.
 * It holds the endpoint used by the client to upload a new load / unload record.
 */
class ReWaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(ReWaybillController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.add-load-unload.summary"),
		addLoadUnload, LoadUnloadJsonVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.add-load-unload.description"););

	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/add-load-unload", addLoadUnload,
		BODY_DTO(LoadUnloadAddDTO::Wrapper, dto),
		execAddLoadUnload(dto, authObject->getPayload()));

private:
	// Create the load / unload record and return it
	LoadUnloadJsonVO::Wrapper execAddLoadUnload(const LoadUnloadAddDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_RE_WAYBILL_CONTROLLER_
