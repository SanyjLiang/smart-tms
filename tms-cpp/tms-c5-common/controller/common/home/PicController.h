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
#ifndef PIC_CONTROLLER_H
#define PIC_CONTROLLER_H
#include "domain/query/common/home/PicQuery.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/common/home/PicVO.h"
using namespace oatpp;
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen
#define API_TAG ZH_WORDS_GETTER("pic.tag")
/**
 * Mobile home carousel controller.
 */
class PicController : public oatpp::web::server::api::ApiController
{
	// Access declaration
	API_ACCESS_DECLARE(PicController);
public:
    API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("pic.list.summary"),
        queryPicList, PicQuery, PicListJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/home/query-all", queryPicList,
        QUERIES(QueryParams, params), execQueryPicList(params.get("type"), authObject->getPayload()));
private:
    PicListJsonVO::Wrapper execQueryPicList(const String& value, const PayloadDTO& payload);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // !PIC_CONTROLLER_H
