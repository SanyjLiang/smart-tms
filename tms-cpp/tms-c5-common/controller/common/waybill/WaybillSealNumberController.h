#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: Yi
 @Date: 2026/11/28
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
#include "domain/dto/common/waybill/WaybillSealNumberDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/common/waybill/ModifyLeadSealVO.h"
#include "domain/dto/PayloadDTO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
class WaybillSealNumberController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillSealNumberController);
public:
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill-seal-number.summary"), modifySealNumber,
		ModifyLeadSealJsonVO::Wrapper, ZH_WORDS_GETTER("waybill-seal-number.tag"),
		info->description = ZH_WORDS_GETTER("waybill-seal-number.description");
		const auto example = createRequestExample();
		info->body.addExample("default", example);
		info->responses.at(Status::CODE_200).addExample("success", responseExample());
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/modify-lead-seal", modifySealNumber,
		BODY_DTO(WaybillSealNumberDTO::Wrapper, dto), execModifySealNumber(dto, authObject->getPayload()));
private:
	static WaybillSealNumberDTO::Wrapper createRequestExample();
	static ModifyLeadSealJsonVO::Wrapper execModifySealNumber(const WaybillSealNumberDTO::Wrapper& dto, const PayloadDTO& payload);
	static ModifyLeadSealJsonVO::Wrapper responseExample();
};
#include OATPP_CODEGEN_END(ApiController)
