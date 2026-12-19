#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/19 21:05:00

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

#include "domain/query/waybill/WaybillQuery.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/waybill/WaybillVO.h"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Waybill controller.
 * Provides the public waybill interfaces:
 * 1. get waybill detail
 * 2. get loading/unloading record list of a waybill
 * 3. get one loading/unloading record
 * 4. add loading/unloading record
 * 5. modify loading/unloading record
 * 6. modify lead seal number
 */
class WaybillController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillController);
public:
	// 1.1 Endpoint info of "get waybill detail"
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.get-detail.summary"),
		queryWaybillDetail,
		WaybillDetailJsonVO::Wrapper,
		API_TAG,
		API_DEF_QUERY_PARAM_BUILD(WaybillDetailQuery);
	);
	// 1.2 Endpoint handler of "get waybill detail"
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/waybill/query-one",
		queryWaybillDetail,
		WaybillDetailQuery,
		execQueryWaybillDetail(query, authObject->getPayload())
	);

	// 2.1 Endpoint info of "get loading/unloading record list"
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.get-voucher-list.summary"),
		queryLoadUnloadRecordList,
		LoadUnloadRecordListJsonVO::Wrapper,
		API_TAG,
		API_DEF_QUERY_PARAM_BUILD(LoadUnloadRecordListQuery);
	);
	// 2.2 Endpoint handler of "get loading/unloading record list"
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/waybill/query-load-unload-all",
		queryLoadUnloadRecordList,
		LoadUnloadRecordListQuery,
		execQueryLoadUnloadRecordList(query)
	);

	// 3.1 Endpoint info of "get one loading/unloading record"
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.get-voucher-detail.summary"),
		queryLoadUnloadDetail,
		LoadUnloadDetailJsonVO::Wrapper,
		API_TAG,
		API_DEF_QUERY_PARAM_BUILD(LoadUnloadDetailQuery);
	);
	// 3.2 Endpoint handler of "get one loading/unloading record"
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET,
		"/app/common/waybill/query-load-unload-one",
		queryLoadUnloadDetail,
		LoadUnloadDetailQuery,
		execQueryLoadUnloadDetail(query)
	);

	// 4. Add loading/unloading record
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.add-waybill.summary"), addLoadUnload, LoadUnloadEditJsonVO::Wrapper, API_TAG);
	// The raw request is needed to fill ip / userAgent of the operation log
	ENDPOINT(API_M_POST, "/app/common/waybill/add-load-unload", addLoadUnload,
		BODY_DTO(AddLoadUnloadDTO::Wrapper, dto),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request)) {
		API_HANDLER_RESP_VO(execAddLoadUnload(dto, authObject->getPayload(), request));
	}

	// 5. Modify loading/unloading record
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.mod-waybill.summary"), modifyLoadUnload, LoadUnloadEditJsonVO::Wrapper, API_TAG);
	// The raw request is needed to fill ip / userAgent of the operation log
	ENDPOINT(API_M_POST, "/app/common/waybill/modify-load-unload", modifyLoadUnload,
		BODY_DTO(ModifyLoadUnloadDTO::Wrapper, dto),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request)) {
		API_HANDLER_RESP_VO(execModifyLoadUnload(dto, authObject->getPayload(), request));
	}

	// 6. Modify lead seal number
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.mod-lead-seal.summary"), modifyLeadSeal, ModifyLeadSealJsonVO::Wrapper, API_TAG);
	ENDPOINT(API_M_POST, "/app/common/waybill/modify-lead-seal", modifyLeadSeal,
		BODY_DTO(ModifyLeadSealDTO::Wrapper, dto),
		API_HANDLER_AUTH_PARAME,
		REQUEST(std::shared_ptr<IncomingRequest>, request)) {
		API_HANDLER_RESP_VO(execModifyLeadSeal(dto, authObject->getPayload(), request));
	}
private:
	// Execute the "get waybill detail" query, the payload carries the caller identity
	WaybillDetailJsonVO::Wrapper execQueryWaybillDetail(const WaybillDetailQuery::Wrapper& query, const PayloadDTO& payload);
	// Execute the "get loading/unloading record list" query
	LoadUnloadRecordListJsonVO::Wrapper execQueryLoadUnloadRecordList(const LoadUnloadRecordListQuery::Wrapper& query);
	// Execute the "get one loading/unloading record" query
	LoadUnloadDetailJsonVO::Wrapper execQueryLoadUnloadDetail(const LoadUnloadDetailQuery::Wrapper& query);
	// Execute the "add loading/unloading record" request, the payload carries the caller identity
	LoadUnloadEditJsonVO::Wrapper execAddLoadUnload(const AddLoadUnloadDTO::Wrapper& dto, const PayloadDTO& payload,
		const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request);
	// Execute the "modify loading/unloading record" request, the payload carries the caller identity
	LoadUnloadEditJsonVO::Wrapper execModifyLoadUnload(const ModifyLoadUnloadDTO::Wrapper& dto, const PayloadDTO& payload,
		const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request);
	// Execute the "modify lead seal number" request, the payload carries the caller identity
	ModifyLeadSealJsonVO::Wrapper execModifyLeadSeal(const ModifyLeadSealDTO::Wrapper& dto, const PayloadDTO& payload,
		const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILL_CONTROLLER_
