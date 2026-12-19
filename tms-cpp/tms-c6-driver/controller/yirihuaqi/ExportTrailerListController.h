/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 15:00:00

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
#ifndef _EXPORT_TRAILER_LIST_CONTROLLER_
#define _EXPORT_TRAILER_LIST_CONTROLLER_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/yirihuaqi/ExportTrailerListQuery.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("trailer.tag")

/**
 * Export trailer list controller.
 */
class ExportTrailerListController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(ExportTrailerListController);
public:
	// Export the matched trailers as an excel file
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("export_trailer_list.summary"), exportTrailerList, ExportTrailerListQuery, Void, API_TAG);
	API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/trailer/export-trailer-list", exportTrailerList, QUERIES(QueryParams, queryParams),
		API_HANDLER_QUERY_PARAM(query, ExportTrailerListQuery, queryParams);
		return execExportTrailerList(query, authObject->getPayload()););

private:
	std::shared_ptr<OutgoingResponse> execExportTrailerList(const ExportTrailerListQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_EXPORT_TRAILER_LIST_CONTROLLER_
