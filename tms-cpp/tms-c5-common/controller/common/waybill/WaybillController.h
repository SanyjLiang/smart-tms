#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: Youmingbigan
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
#ifndef WAYBILL_CONTROLLER_H
#define WAYBILL_CONTROLLER_H
#include "domain/query/common/waybill/WaybillDetailQuery.h"
#include "domain/vo/common/waybill/WaybillDetailVO.h"
#include "domain/dto/PayloadDTO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen
#define API_TAG ZH_WORDS_GETTER("waybill.tag")
/**
 * Mobile waybill controller.
 */
class WaybillController : public oatpp::web::server::api::ApiController
{
	// Access declaration
	API_ACCESS_DECLARE(WaybillController);
public:
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("waybill.detail.summary"),
        queryWaybillDetail, WaybillDetailQuery, WaybillDetailJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/waybill/query-one", queryWaybillDetail,
        QUERIES(QueryParams, params), execQueryById(params.get("waybillId"), authObject->getPayload()));
private:
    WaybillDetailJsonVO::Wrapper execQueryById(const String& value, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // !WAYBILL_CONTROLLER_H
