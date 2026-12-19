#pragma once
/*  Copyright Zero One Star. All rights reserved.
  @Author: awei
  @Date: 2022/10/25 0:27:04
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
#ifndef _COMMONCONTROLLER_
#define _COMMONCONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "../../domain/dto/CommonDTO.h"
#include "../../domain/vo/CommonVO.h"
#include "../../../lib-oatpp/include/ApiHelper.h"
#include "../../../lib-oatpp/include/domain/vo/JsonVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen

#define API_TAG ZH_WORDS_GETTER("common.tag")

class CommonController : public oatpp::web::server::api::ApiController {
	API_ACCESS_DECLARE(CommonController);
public:
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("common.queryLoadinglist.summary"), queryLoadinglist, LoadingListJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int64, "waybill_id", ZH_WORDS_GETTER("common.field.waybill_id"), 1, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/common/queryLoadinglist", queryLoadinglist, QUERY(Int64, waybill_id), execqueryLoadinglist(waybill_id));

	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("common.queryLoading.summary"), queryLoading, LoadingJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int64, "waybill_id", ZH_WORDS_GETTER("common.field.waybill_id"), 1, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/common/queryLoading", queryLoading, QUERY(Int64, waybill_id), execqueryLoading(waybill_id));

	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("common.add-loading.summary"), addloading, Int64JsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/common/add-loading", addloading, BODY_DTO(ADD_loadingDTO::Wrapper, dto), execAddloading(dto));

	LoadingListJsonVO::Wrapper execqueryLoadinglist(const Int64& waybill_id);
	LoadingJsonVO::Wrapper execqueryLoading(const Int64& waybill_id);
	Int64JsonVO::Wrapper execAddloading(const ADD_loadingDTO::Wrapper& dto);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _COMMONCONTROLLER_
