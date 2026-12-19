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
#ifndef _HERMIR_WAYBILL_VOUCHER_CONTROLLER_H_
#define _HERMIR_WAYBILL_VOUCHER_CONTROLLER_H_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/waybill/WaybillQuery.h"
#include "domain/vo/waybill/WaybillVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * Load / unload controller.
 * It holds the endpoint used by the client to query one load / unload record.
 */
class WaybillVoucherController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillVoucherController);
public:
	// Endpoint info definition
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("waybill.query-load-unload-one.summary"),
		getWaybillVoucher, LoadUnloadJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(LoadUnloadDetailQuery);
		info->responses.at(Status::CODE_200).addExample(
			"success", execGetWaybillVoucher(LoadUnloadDetailQuery::createShared())););

	// Endpoint binding
	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/app/common/waybill/query-load-unload-one",
		getWaybillVoucher, LoadUnloadDetailQuery,
		execGetWaybillVoucher(query));

private:
	// Query one load / unload record
	static LoadUnloadJsonVO::Wrapper execGetWaybillVoucher(const LoadUnloadDetailQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_HERMIR_WAYBILL_VOUCHER_CONTROLLER_H_
