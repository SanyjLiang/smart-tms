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
#ifndef _WAYBILL_CONTROLLER_
#define _WAYBILL_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Waybill controller.
 * It holds the endpoint used by the client to modify the lead seal number of a waybill.
 */
class WaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.modify-lead-seal.summary"),
		modifySealNumber, ModifyLeadSealJsonVO::Wrapper, API_TAG,
		info->description = ZH_WORDS_GETTER("waybill.modify-lead-seal.description"););

	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/modify-lead-seal", modifySealNumber,
		BODY_DTO(ModifyLeadSealDTO::Wrapper, dto),
		execModifySealNumber(dto, authObject->getPayload()));

private:
	// Update the lead seal number and return it
	ModifyLeadSealJsonVO::Wrapper execModifySealNumber(const ModifyLeadSealDTO::Wrapper& dto,
		const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILL_CONTROLLER_
