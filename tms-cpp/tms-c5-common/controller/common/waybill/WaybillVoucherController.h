#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: R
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
#ifndef _WAYBILL_VOUCHER_CONTROLLER_
#define _WAYBILL_VOUCHER_CONTROLLER_
#include "domain/query/common/waybill/WaybillVoucherQuery.h"
#include "domain/dto/common/waybill/WaybillVoucherDTO.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/common/waybill/WaybillVoucherVO.h"
#include "domain/vo/common/waybill/LoadUnloadEditVO.h"
#include "domain/dto/PayloadDTO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("waybill.voucher.tags.t1")
/**
 * Loading/unloading voucher controller.
 * Provides the public interfaces below:
 * 1. get the loading/unloading record list of one waybill
 * 2. get one loading/unloading record
 * 3. add a loading/unloading record
 */
class WaybillVoucherController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillVoucherController);
public:
	// 1. Endpoint of "get the loading/unloading record list"
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.voucher.list.summary"), queryList,
		WaybillVoucherPageJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(WaybillVoucherQuery);
		info->queryParams["waybillId"].addExample("default", Int64(1001));
		info->queryParams["type"].addExample("default", Int32(1));
		// The page parameters have initial values in PageQuery, so they are not required.
		// Their examples are generated from those initial values automatically,
		// adding another "default" example here would produce a duplicated key in the OAS document.
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/waybill/query-load-unload-all", queryList,
		WaybillVoucherQuery, execQueryList(query, authObject->getPayload()));
	// 2. Endpoint of "get one loading/unloading record"
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.voucher.detail.summary"), queryDetail,
		WaybillVoucherJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(WaybillVoucherDetailQuery);
		info->queryParams["voucherId"].addExample("default", Int64(9001));
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/waybill/query-load-unload-one", queryDetail,
		WaybillVoucherDetailQuery, execQueryDetail(query, authObject->getPayload()));
	// 3. Endpoint of "add a loading/unloading record"
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("waybill.voucher.add.summary"), addVoucher, LoadUnloadEditJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/app/common/waybill/add-load-unload", addVoucher,
		BODY_DTO(WaybillVoucherAddDTO::Wrapper, dto), execAddVoucher(dto, authObject->getPayload()));
private:
	// Execute the "get the loading/unloading record list" query
	WaybillVoucherPageJsonVO::Wrapper execQueryList(const WaybillVoucherQuery::Wrapper& query, const PayloadDTO& payload);
	// Execute the "get one loading/unloading record" query
	WaybillVoucherJsonVO::Wrapper execQueryDetail(const WaybillVoucherDetailQuery::Wrapper& query, const PayloadDTO& payload);
	// Execute the "add a loading/unloading record" operation
	LoadUnloadEditJsonVO::Wrapper execAddVoucher(const WaybillVoucherAddDTO::Wrapper& dto, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_WAYBILL_VOUCHER_CONTROLLER_
