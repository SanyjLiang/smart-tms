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
#ifndef _CELINE_WAYBILL_CONTROLLER_H_
#define _CELINE_WAYBILL_CONTROLLER_H_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Load / unload controller.
 * It holds the endpoint used by the client to modify an existing load / unload record.
 */
class CelineWaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(CelineWaybillController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.modify-load-unload.summary"),
		modifyLoadUnload, LoadUnloadJsonVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.modify-load-unload.description"););

	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/modify-load-unload", modifyLoadUnload,
		BODY_DTO(LoadUnloadModifyDTO::Wrapper, dto),
		execModifyLoadUnload(dto, authObject->getPayload()));

private:
	// Update the load / unload record and return it
	LoadUnloadJsonVO::Wrapper execModifyLoadUnload(const LoadUnloadModifyDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_CELINE_WAYBILL_CONTROLLER_H_
